/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */
#include "seafloor_survey.h"
#include "mothership.h"
#include <vector>
#include <algorithm>


SeafloorSurvey::SeafloorSurvey(int robotCount) : robotCount(robotCount), debrisByRobot(robotCount) {}


void SeafloorSurvey::recordDebris(Location location)
{
  std::vector<int> &segments = debrisByRobot[location.robot];
  
  if (segments.empty() || segments.back() < location.segment){
    segments.push_back(location.segment);
  }
}

int SeafloorSurvey::countDebris(int robot, int low, int high) const{
  const std::vector<int> &segments = debrisByRobot[robot];
  auto lo = std::lower_bound(segments.begin(), segments.end(), low);
  auto hi = std::upper_bound(segments.begin(), segments.end(), high);
  return static_cast<int>(hi - lo);
}


// signal strength is determined by curr robot's debris @ loc & neighbors' debris @ loc 
int SeafloorSurvey::getSignalStrength(Location location) const
{
  const int robot = location.robot;
  const int segment = location.segment;

  // curr robot's debris, ONLY BEHIND US
  int signal = countDebris(robot, segment - SIGNAL_RANGE, segment);

  // curr robot's neighbors
  const int left = (robot - 1 + robotCount) % robotCount;
  const int right = (robot + 1) % robotCount;

  if (left != robot){
    signal += countDebris(left, segment-SIGNAL_RANGE, segment + SIGNAL_RANGE);
  } if (right != robot && right!= left){
    signal += countDebris(right,segment-SIGNAL_RANGE, segment + SIGNAL_RANGE);
  }
    return signal;

}