#pragma once

#include "syati.h"
#include "Game/Map/CollisionParts.h"

class CollisionParts;

    class PhantomShipBridge : public LiveActor {
    public:
        PhantomShipBridge(const char *pName);

        virtual void init(const JMapInfoIter &rIter);
        virtual void calcAnim();

        void startMoveA();
        void startMoveB();
        void setStateMoveA();
        void exeMoveA();
        void exeMoveB();

        CollisionParts* mMoveCollision;
        bool mPlaySound; // NEW (arg_0)
    };

    namespace NrvPhantomShipBridge {
        NERVE(NrvWait);
        NERVE(NrvMoveA);
        NERVE(NrvMoveB);
    };

/*
#define NrvPhantomShipBridgeWait &neo::NrvPhantomShipBridge::NrvWait::sInstance
#define NrvPhantomShipBridgeMoveA &neo::NrvPhantomShipBridge::NrvMoveA::sInstance
#define NrvPhantomShipBridgeMoveB &neo::NrvPhantomShipBridge::NrvMoveB::sInstance
*/