/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  explicit SeafloorSurvey(int robotCount);

  int countDebris(int robot, int low, int high) const;
  int getSignalStrength(Location location) const;

  void recordDebris(Location location);


private:
  std::vector<Location> debrisLocations; // TOY APPROACH
  int robotCount;
  std::vector<std::vector<int>> debrisByRobot;
  // int discoveriesRecorded = 0; // EXAMPLE
};
