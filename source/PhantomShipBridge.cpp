#include "PhantomShipBridge.h"

/*
*	Author : Aurum	| SyatiManager revival : Myron Dragon
*
*
*	Obj_Arg0 : avoid SE_SY_READ_RIDDLE_S to being played when the bridge fall for the first time.
*	Use SW_A to made the bridge fall for the first time.
*	Use SW_B to made the bridge fall a second time.
*	
*
*	Note : idk why but MR::startActionSound won't want to work, so i used others functions for sounds. (take it from the SMG1 decomp of this object.)
*
*
*
*/
	PhantomShipBridge::PhantomShipBridge(const char *pName) : LiveActor(pName) {
		
		mMoveCollision = NULL;
		mPlaySound = false;
	}

	void PhantomShipBridge::init(const JMapInfoIter &rIter) {
		MR::processInitFunction(this, rIter, false);
		MR::initDefaultPos(this, rIter);
		
		MR::getJMapInfoArg0NoInit(rIter, &mPlaySound); //NEW

		const char *objectName;
		MR::getObjectName(&objectName, rIter);

		MR::connectToSceneCollisionMapObj(this);
		initNerve(&NrvPhantomShipBridge::NrvWait::sInstance, 0);

		initEffectKeeper(0, NULL, false);

		initHitSensor(2);
		HitSensor *bodySensor = MR::addBodyMessageSensorMapObj(this);
		HitSensor *moveSensor = MR::addHitSensor(this, "Move", ATYPE_MAP_OBJ_MOVE_COLLISION, 0, 0.0f, TVec3f(0.0f, 0.0f, 0.0f));

		MR::initCollisionParts(this, objectName, getSensor("Body"), NULL);
		mMoveCollision = MR::createCollisionPartsFromLiveActor(this, "Move", moveSensor, MR::getJointMtx(this, "Move"), MR::CollisionScaleType_Default);
		MR::validateCollisionParts(mMoveCollision);

		initSound(4, objectName, NULL, TVec3f(0.0f, 0.0f, 0.0f));
		MR::setClippingTypeSphere(this, 2000.0f);

		makeActorAppeared();

		if (MR::useStageSwitchReadB(this, rIter)) {
			MR::listenStageSwitchOnB(this, MR::Functor(this, &startMoveB));
		}

		if (MR::useStageSwitchReadA(this, rIter)) {
			MR::listenStageSwitchOnA(this, MR::Functor(this, &startMoveA));
		}
		else {
			setStateMoveA();
		}
	}

	void PhantomShipBridge::calcAnim() {
		LiveActor::calcAnim();
		mMoveCollision->setMtx();
	}

	void PhantomShipBridge::startMoveA() {
		setNerve(&NrvPhantomShipBridge::NrvMoveA::sInstance);
	}

	void PhantomShipBridge::startMoveB() {
		setNerve(&NrvPhantomShipBridge::NrvMoveB::sInstance);
	}

	void PhantomShipBridge::setStateMoveA() {
		MR::startAction(this, "MoveA");
		MR::setBckFrameEndAndStop(this);

		MR::calcAnimDirect(this);
		TMtx34f mtx;
		JMath::gekko_ps_copy12(&mtx, mMoveCollision->_0);
		mMoveCollision->makeEqualScale(mtx);
		//mMoveCollision->resetAllMtxPrivate(mtx); Needed?
		mMoveCollision->_CE = true;

		setNerve(&NrvPhantomShipBridge::NrvWait::sInstance);
	}

	void PhantomShipBridge::exeMoveA() {
		if (MR::isFirstStep(this)) {
			MR::invalidateClipping(this);

			if (!MR::isPlayerDead()) {
				if (!mPlaySound) {
				MR::startSystemSE("SE_SY_READ_RIDDLE_S", -1, -1); //MR::startActionSound(this, "Riddle", -1, -1, -1);
				}
			}

			MR::startAction(this, "MoveA");
		}

		if (MR::isLessStep(this, 55)) {
			MR::startLevelSound(this, "SE_OJ_LV_NUT_SHIP_BRIDGE_MV", -1, -1, -1); //MR::startActionSound(this, "Move", -1, -1, -1);
		}

		if (MR::isStep(this, 55)) {
			MR::startSound(this, "SE_OJ_FALL_BRIDGE_LAND", -1, -1); //MR::startActionSound(this, "Land", -1, -1, -1);
			MR::shakeCameraNormal();
			MR::validateClipping(this);
		}
	}

	void PhantomShipBridge::exeMoveB() {
		if (MR::isFirstStep(this)) {
			MR::invalidateClipping(this);
			MR::startSound(this, "SE_OJ_PTM_SHIP_BRIDGE_FALL", -1, -1); //MR::startActionSound(this, "Fall", -1, -1, -1);
			MR::startAction(this, "MoveB");
		}

		if (MR::isLessStep(this, 55)) {
			MR::startLevelSound(this, "SE_OJ_LV_NUT_SHIP_BRIDGE_MV", -1, -1, -1); //MR::startActionSound(this, "Move", -1, -1, -1);
		}

		if (MR::isStep(this, 55)) {
			MR::startSound(this, "SE_OJ_FALL_BRIDGE_LAND", -1, -1); //MR::startActionSound(this, "Land", -1, -1, -1);
			MR::shakeCameraNormal();
			MR::validateClipping(this);
		}
	}

	namespace NrvPhantomShipBridge {
		void NrvWait::execute(Spine *pSpine) const {}

		void NrvMoveA::execute(Spine *pSpine) const {
			PhantomShipBridge* pActor = (PhantomShipBridge*)pSpine->mExecutor;
			pActor->exeMoveA();
		}

		void NrvMoveB::execute(Spine *pSpine) const {
			PhantomShipBridge* pActor = (PhantomShipBridge*)pSpine->mExecutor;
			pActor->exeMoveB();
		}

		NrvWait(NrvWait::sInstance);
		NrvMoveA(NrvMoveA::sInstance);
		NrvMoveB(NrvMoveB::sInstance);
	}

