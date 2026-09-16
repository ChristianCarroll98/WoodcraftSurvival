// Copyright (c) 2026 Christian Carroll. All Rights Reserved.

#pragma once

#include "Animation/AnimNotifies/AnimNotify.h"
#include "Core/WoodcraftTypes.h"
#include "AnimNotify_CraftVisibility.generated.h"

/**
 * Place on an FPArms TwoHanded craft montage at the frame a held item or
 * presentation mesh should hide, show, or swap. One notify per hand.
 */
UCLASS()
class WOODCRAFTSURVIVAL_API UAnimNotify_CraftVisibility : public UAnimNotify
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft")
	EHand Hand = EHand::Left;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft")
	ECraftVisibilityTarget Target = ECraftVisibilityTarget::HeldItem;

	/** When set, Target becomes visible and the other target on this hand hides. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft")
	bool bSwapToThis = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Craft", meta = (EditCondition = "!bSwapToThis"))
	bool bVisible = false;

	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;
};
