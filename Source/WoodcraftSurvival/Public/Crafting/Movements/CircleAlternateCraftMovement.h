// Copyright (c) 2026 Christian Carroll. All Rights Reserved.

#pragma once

#include "Crafting/Movements/CraftMovement.h"
#include "CircleAlternateCraftMovement.generated.h"

/**
 * Live detector state for one CircleAlternate stage.
 * Owned by the session. Evaluated by the movement module.
 */
struct FCircleAlternateState
{
	FVector2D Cursor = FVector2D::ZeroVector;
	float LastAngle = 0.f;
	bool bHasLastAngle = false;
	float SliceAccum = 0.f;
	/** −1 = forward / CW. +1 = return / CCW. Flips at ForwardPortion of the slice. */
	int32 SliceSign = -1;
};

/**
 * Opposite-direction circle slices (cordage twist).
 * Arms playhead comes from slices. Fiber presentations sample stage Progress.
 */
UCLASS(EditInlineNew, DefaultToInstanced)
class WOODCRAFTSURVIVAL_API UCircleAlternateCraftMovement : public UCraftMovement
{
	GENERATED_BODY()

public:

	UCircleAlternateCraftMovement();

	/** Radians for one full slice (forward + return). Default 2π so each half is π at ForwardPortion 0.5. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist", meta = (ClampMin = "0.1"))
	float SliceRadians = 6.283185f;

	/**
	 * Fraction of SliceRadians that must travel forward / CW before the detector wants the return.
	 * Return uses (1 − ForwardPortion). 0.5 = even forth and back.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist", meta = (ClampMin = "0.05", ClampMax = "0.95"))
	float ForwardPortion = 0.5f;

	/** Authored circle radius for the virtual pointer cursor. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist", meta = (ClampMin = "0.1"))
	float GestureRadius = 12.f;

	/** Virtual-cursor units per unit of CraftPointer. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist", meta = (ClampMin = "0.0"))
	float PointerSensitivity = 0.25f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist|Strength")
	float PlantedLinearStrength = 1000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist|Strength")
	float PlantedAngularStrength = 1000.f;

	/**
	 * Integrate PointerDelta into State.Cursor.
	 * Returns accepted radians in the current segment direction (0 if deadzone or wrong way).
	 * Flips SliceSign when SliceAccum crosses ForwardPortion of the slice.
	 * Wraps SliceAccum and resets to forward when the slice completes.
	 */
	float EvaluateSlice(FVector2D PointerDelta, FCircleAlternateState& State) const;

	/** 0–1 through the current slice (forward + return). Same value drives the TwoHanded tail, always forward. */
	float GetSliceAlpha(const FCircleAlternateState& State) const;
};
