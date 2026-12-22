-- Eye of Dar'Khan (16320) spawns with waypoint movement but no path.
-- The runtime GUID low value from the log is not the creature spawn guid,
-- so target the entry instead of a single guid.
UPDATE `creature` SET `MovementType` = 0 WHERE `id` = 16320 AND `MovementType` = 2;
