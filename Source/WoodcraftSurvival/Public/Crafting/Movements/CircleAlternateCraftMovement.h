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
	/** −1 = forward / CW. +1 = return / CCW. Flips at half of SliceRadians. */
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

	/** Radians for one full slice (forward + return). Each direction is half. Default 2π. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist", meta = (ClampMin = "0.1"))
	float SliceRadians = 6.283185f;

	/**
	 * Where the TwoHanded tail switches from the CW clip to the CCW clip.
	 * Work and the mouse flip stay 50 / 50. This is pose only.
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
	 * Flips SliceSign at half of SliceRadians. Wraps and resets to forward when the slice completes.
	 */
	float EvaluateSlice(FVector2D PointerDelta, FCircleAlternateState& State) const;

	/** 0–1 through the current slice by work (0.5 at the direction flip). */
	float GetSliceAlpha(const FCircleAlternateState& State) const;

	/** 0–1 along the TwoHanded tail. Remaps the 50 / 50 work halves onto ForwardPortion. */
	float GetArmsAlpha(const FCircleAlternateState& State) const;
};
