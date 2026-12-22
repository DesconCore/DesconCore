-- DB update 2026_12_22_00 -> 2026_12_22_01
--
-- Eye of Dar'Khan spawn guid 13119 was set to waypoint movement
-- (MovementType = 2) but has no waypoint path (path id 0), which logs
-- "doesn't have waypoint path id: 0" on startup. Upstream spawns of
-- this creature use idle or random movement, never a waypoint path,
-- so set this spawn to idle.
UPDATE `creature` SET `MovementType` = 0, `CurrentWaypointID` = 0 WHERE `guid` = 13119;
