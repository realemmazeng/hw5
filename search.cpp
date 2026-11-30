/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>

Search::Search(Mothership &mothership)
    : mothership(mothership), seafloorSurvey(mothership.getRobotCount()), robotCount(mothership.getRobotCount()), limit(mothership.getRobotCount(), TETHER_LENGTH){
      for (const Location &abyss : mothership.getAbysses()){
        limit[abyss.robot] = std::min(limit[abyss.robot],abyss.segment-1);
      }
    }

int Search::position(int robot) const {
  return mothership.getRobotPosition(robot);
}

int Search::wrap(int robot) const {
  return ((robot % robotCount) + robotCount)% robotCount;
}

bool Search::isDense(int robot) const{
  const int pos = position(robot);
  return seafloorSurvey.countDebris(robot, pos - DENSE_WINDOW+1, pos)>= DENSE_COUNT;

}

Search::DriveOutcome Search::drive(int robot, int target, bool stopWhenDense){
  target = std::min(target, limit[robot]);
  if (position(robot) >= target){
    return DriveOutcome::ReachedTarget;
  }
mothership.switchToRobot(robot);

while (position(robot) < target){
  const int distance = std::min(MAX_SEGMENTS_PER_DRIVE, target - position(robot));
  const DriveResult result = mothership.driveActiveRobot(distance);

  if (result.reason == DriveStopReason::ShipwreckFound){
    wreck = Location{robot, position(robot)};
    return DriveOutcome::FoundWreck;
  }

  if (result.reason == DriveStopReason::DebrisFound){
    seafloorSurvey.recordDebris({robot, position(robot)});
    if (stopWhenDense &&isDense(robot)){
      return DriveOutcome::HitDenseDebris;
    }
  }

  if (result.segmentsMoved == 0){
    break;
  }
}
return DriveOutcome::ReachedTarget;
}

bool Search::driveThroughCluster(int robot, int clusterStart, int atLeast, int &lastDense, bool &sawDense){
  int target = atLeast;
  while (true){
    const DriveOutcome outcome = drive(robot, target, true);
    if (outcome == DriveOutcome::FoundWreck){
      return true;
    }
    if (outcome == DriveOutcome::ReachedTarget){
      return false;
    }
    const int pos = position(robot);
    if (pos >= clusterStart){
      sawDense = true;
      lastDense = std::max(lastDense, pos);
      target =std::max(target, lastDense + QUIET_GAP);
    }
  }
}

bool Search::investigate(int scout){
  const int clusterStart = std::max(0, position(scout) - 2 * DENSE_WINDOW);
  int lastDense = position(scout);
  bool sawDense = true;

  if (driveThroughCluster(scout, clusterStart, lastDense + QUIET_GAP, lastDense, sawDense)){
    return true;
  } 
  if (robotCount == 1){
    return false;
  }
  const int first = wrap(scout + 1);
  const int second = wrap(scout - 1 );

  bool firstIsCore = false;
  int firstLast = lastDense;
  if (driveThroughCluster(first, clusterStart, lastDense + QUIET_GAP, firstLast, firstIsCore)){
    return true;
  }
  if (firstIsCore || second == first){
    return false;
  }
  bool secondIsCore = false;
  int secondLast = lastDense;
  return driveThroughCluster(second, clusterStart, lastDense + QUIET_GAP, secondLast, secondIsCore);
}

SearchResult Search::findShipwreck(){
  std::vector<int> scouts;
  for (int robot = 0; robot < robotCount; robot += SCOUT_SPACING){
    scouts.push_back(robot);
  }

  for (int depth = SCOUT_STEP; !scouts.empty(); depth += SCOUT_STEP){
    for(int scout : scouts){
      DriveOutcome outcome = drive(scout, depth, true);
      while (outcome == DriveOutcome::HitDenseDebris){
        if (investigate(scout)){
          return SearchResult{true,wreck};
        }
        outcome = drive(scout, depth, true);
      }
      if (outcome == DriveOutcome::FoundWreck){
        return SearchResult{true,wreck};
      }
    }

    scouts.erase(std::remove_if(scouts.begin(), scouts.end(), [this](int robot){
      return position(robot)>= limit[robot]; }), scouts.end());
  }

  for (int robot = 0; robot < robotCount; ++robot){
    if (drive(robot, limit[robot],false) == DriveOutcome::FoundWreck){
      return SearchResult{true,wreck};
    }
  }
  return SearchResult{false, Location{}};
}