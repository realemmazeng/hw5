/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once
#include <vector>
#include "mothership.h"
#include "seafloor_survey.h"

// #include "examples/robot_selector.h" // EXAMPLE

class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  Mothership &mothership; // REQUIRED

  SeafloorSurvey seafloorSurvey; // OPTIONAL

  enum class DriveOutcome{
    ReachedTarget,
    FoundWreck,
    HitDenseDebris
  };

  int robotCount;
  std::vector<int> limit;
  Location wreck{};

  constexpr static int SCOUT_SPACING = 3;
  constexpr static int SCOUT_STEP = 2'000;
  constexpr static int DENSE_WINDOW = 1'000;
  constexpr static int DENSE_COUNT = 6;
  constexpr static int QUIET_GAP = 3'000;

  int position(int robot) const;
  int wrap(int robot) const;
  bool isDense(int robot) const;

  DriveOutcome drive(int robot, int target, bool stopWhenDense);
  bool driveThroughCluster(int robot, int clusterStart, int atLeast, int &lastDense, bool &sawDense);
  bool investigate(int scout);

  // int robotsExplored = 0; // EXAMPLE
  // RobotSelector robotSelector; // EXAMPLE

  // bool isReachable(int robot) const; // EXAMPLE
};
