// Resolved merge for boss_infinite.cpp
// Replace everything from "struct boss_infinite_corruptor" to the end of
// the file with the code below. Keep the includes and enums above it
// (Spells, Events, Yells and Misc, including SAY_SUCCESS).

struct boss_infinite_corruptor : public BossAI
{
    boss_infinite_corruptor(Creature* creature) : BossAI(creature, BOSS_INFINITE_CORRUPTOR)
    {
        events.ScheduleEvent(EVENT_SPELL_CHANNEL_VISUAL, 0s);
    }

    uint32 beamTimer = 0;
    ObjectGuid TimeRiftGUID;
    ObjectGuid GuardianGUID;

    void Reset() override
    {
        _Reset();

        if (Creature* timeRift = getTimeRift())
            timeRift->DespawnOrUnsummon();

        if (Creature* guardian = getGuardian())
            guardian->DespawnOrUnsummon();

        if (instance->GetData(DATA_GUARDIANTIME_EVENT) == NOT_STARTED)
            me->DespawnOrUnsummon(500ms);

        if (Creature* TimeRift = me->SummonCreature(NPC_TIME_RIFT, 2337.6f, 1270.0f, 132.95f, 2.79f))
            TimeRiftGUID = TimeRift->GetGUID();

        if (Creature* Guardian = me->SummonCreature(NPC_GUARDIAN_OF_TIME, 2319.3f, 1267.7f, 132.8f, 1.0f))
            GuardianGUID = Guardian->GetGUID();

        beamTimer = 1;
    }

    void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id == SPELL_CORRUPTION_OF_TIME_CHANNEL)
            target->CastSpell(target, SPELL_CORRUPTION_OF_TIME_AURA, true);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        // Optional boss off the escort route: skip BossAI::JustEngagedWith so its
        // zone combat pulse doesn't pull players still on the event
        instance->SetBossState(BOSS_INFINITE_CORRUPTOR, IN_PROGRESS);
        me->InterruptNonMeleeSpells(false);
        events.ScheduleEvent(EVENT_SPELL_VOID_STRIKE, 8s);
        events.ScheduleEvent(EVENT_SPELL_CORRUPTING_BLIGHT, 12s);
        Talk(SAY_AGGRO);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (me->HasReactState(REACT_PASSIVE))
            return;

        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_DEATH);

        if (getGuardian() && getTimeRift())
        {
            getGuardian()->SetFacingToObject(killer);
            getGuardian()->DespawnOrUnsummon(15s);
            getGuardian()->RemoveAllAuras();
            getGuardian()->AI()->Talk(SAY_SUCCESS);
            getTimeRift()->DespawnOrUnsummon(1s);
        }

        // Not _JustDied: it despawns the summons right away, cutting the
        // Guardian's thanks and the delayed despawns above
        instance->SetBossState(BOSS_INFINITE_CORRUPTOR, DONE);
        instance->SetData(DATA_SHOW_INFINITE_TIMER, NOT_STARTED);
        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CORRUPTING_BLIGHT);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == MOVEMENT_TIME_RIFT)
        {
            me->DespawnOrUnsummon(5s);
            instance->SetBossState(BOSS_INFINITE_CORRUPTOR, FAIL);
        }
    }

    void DoAction(int32 param) override
    {
        if (!me->IsAlive())
            return;

        if (param == ACTION_RUN_OUT_OF_TIME)
        {
            Talk(SAY_FAIL);

            if (getTimeRift() && getGuardian())
            {
                getGuardian()->DespawnOrUnsummon();
                getTimeRift()->DespawnOrUnsummon(8s);

                if (me->IsWithinDist2d(getTimeRift(), 5.0f))
                    MovementInform(POINT_MOTION_TYPE, MOVEMENT_TIME_RIFT);
                else
                    me->GetMotionMaster()->MovePoint(MOVEMENT_TIME_RIFT, getTimeRift()->GetPosition()); // @todo offset
            }
            else
                MovementInform(POINT_MOTION_TYPE, MOVEMENT_TIME_RIFT);
        }
    }

    Creature* getTimeRift() { return ObjectAccessor::GetCreature(*me, TimeRiftGUID); }
    Creature* getGuardian() { return ObjectAccessor::GetCreature(*me, GuardianGUID); }

    void UpdateAI(uint32 diff) override
    {
        if (beamTimer)
        {
            beamTimer += diff;
            if (beamTimer >= 2000)
            {
                me->CastSpell(me, SPELL_CORRUPTION_OF_TIME_CHANNEL, true);
                beamTimer = 0;
            }
        }

        if (UpdateVictim())
        {
            // Spell Channel Visual
            me->InterruptNonMeleeSpells(false);
        }

        DoMeleeAttackIfReady();

        events.Update(diff);

        switch (events.ExecuteEvent())
        {
        case EVENT_SPELL_VOID_STRIKE:
            DoCastVictim(SPELL_VOID_STRIKE);
            events.Repeat(8s);
            break;
        case EVENT_SPELL_CORRUPTING_BLIGHT:
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                DoCast(target, SPELL_CORRUPTING_BLIGHT);
            events.Repeat(12s);
            break;
        case EVENT_SPELL_CHANNEL_VISUAL:
            if (getGuardian())
                me->CastSpell(getGuardian(), SPELL_CHANNEL_VISUAL, true);
            break;
        }
    }
};

void AddSC_boss_infinite_corruptor()
{
    RegisterCullingOfStratholmeCreatureAI(boss_infinite_corruptor);
}
