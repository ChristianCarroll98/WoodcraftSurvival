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
	/** First slice is clockwise (−1). Flips after each completed slice. */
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

	/** Radians that complete one slice before the direction flips. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Twist", meta = (ClampMin = "0.1"))
	float SliceRadians = 3.141593f;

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
	 * Returns accepted radians in the current slice direction (0 if deadzone or wrong way).
	 * Wraps SliceAccum and flips SliceSign when a slice completes.
	 */
	float EvaluateSlice(FVector2D PointerDelta, FCircleAlternateState& State) const;

	/** 0–1 through the current slice. */
	float GetSliceAlpha(const FCircleAlternateState& State) const;
};
