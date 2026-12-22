-- Restore Sickly Gazelle spawn 13119 (entry 12296, The Barrens), which an
-- earlier version of 2026_12_22_01.sql wrongly set to idle by mistaking the
-- Eye of Dar'Khan runtime GUID low value for a creature spawn guid.
-- Its wander_distance was left untouched, so random movement is restored.
UPDATE `creature` SET `MovementType` = 1 WHERE `guid` = 13119 AND `id` = 12296 AND `MovementType` = 0 AND `wander_distance` > 0;
