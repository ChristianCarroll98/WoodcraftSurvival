// Copyright (c) 2026 Christian Carroll. All Rights Reserved.

#include "Crafting/Movements/CircleAlternateCraftMovement.h"

UCircleAlternateCraftMovement::UCircleAlternateCraftMovement()
{
}

float UCircleAlternateCraftMovement::EvaluateSlice(FVector2D PointerDelta, FCircleAlternateState& State) const
{
	State.Cursor += PointerDelta * PointerSensitivity;
	const float MaxRadius = FMath::Max(GestureRadius, 0.1f);
	const float Radius = State.Cursor.Size();
	if (Radius > MaxRadius)
	{
		State.Cursor *= MaxRadius / Radius;
	}

	const float Deadzone = MaxRadius * 0.35f;
	if (State.Cursor.Size() < Deadzone)
	{
		return 0.f;
	}

	const float Angle = FMath::Atan2(State.Cursor.Y, State.Cursor.X);
	if (!State.bHasLastAngle)
	{
		State.LastAngle = Angle;
		State.bHasLastAngle = true;
		return 0.f;
	}

	const float DeltaAngle = FMath::FindDeltaAngleRadians(State.LastAngle, Angle);
	State.LastAngle = Angle;
	if (DeltaAngle == 0.f) return 0.f;

	const int32 DeltaSign = (DeltaAngle > 0.f) ? 1 : -1;
	if (DeltaSign != State.SliceSign) return 0.f;

	const float Slice = FMath::Max(SliceRadians, 0.1f);
	const float Forward = FMath::Clamp(ForwardPortion, 0.05f, 0.95f);
	const float TurnAt = Slice * Forward;
	const float SegmentEnd = (State.SliceSign < 0) ? TurnAt : Slice;
	const float Room = FMath::Max(SegmentEnd - State.SliceAccum, 0.f);

	float Accepted = FMath::Abs(DeltaAngle);
	if (Accepted > Room) Accepted = Room;
	if (Accepted <= 0.f) return 0.f;

	State.SliceAccum += Accepted;
	if (State.SliceSign < 0)
	{
		if (State.SliceAccum >= TurnAt)
		{
			State.SliceSign = 1;
		}
	}
	else if (State.SliceAccum >= Slice)
	{
		State.SliceAccum -= Slice;
		State.SliceSign = -1;
	}

	return Accepted;
}

float UCircleAlternateCraftMovement::GetSliceAlpha(const FCircleAlternateState& State) const
{
	return FMath::Clamp(State.SliceAccum / FMath::Max(SliceRadians, 0.1f), 0.f, 1.f);
}
