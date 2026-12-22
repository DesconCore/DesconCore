-- DB update 2026_10_06_06 -> 2026_12_22_00
--
-- Fix spell_proc entry for Stormchops (43730): SpellPhaseMask was not
-- defined, so the proc was never triggered.
UPDATE `spell_proc` SET `SpellPhaseMask` = 2 WHERE `SpellId` = 43730;
