-- DB update 2026_12_22_01 -> 2026_12_22_02
--
-- More old Eye of Dar'Khan (entry 16320) spawns are set to waypoint
-- movement (MovementType = 2) but have no waypoint path (path id 0),
-- which logs "doesn't have waypoint path id: 0" on startup (for
-- example guid 12584, after guid 13119 was fixed in 2026_12_22_01).
-- Upstream spawns of this creature use idle or random movement, never
-- a waypoint path, so set every such spawn to idle. The entry is
-- stored in id1, with id2/id3 as alternate entries.
UPDATE `creature` SET `MovementType` = 0 WHERE (`id1` = 16320 OR `id2` = 16320 OR `id3` = 16320) AND `MovementType` = 2;
