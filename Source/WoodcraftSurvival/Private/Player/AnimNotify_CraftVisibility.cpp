// Copyright (c) 2026 Christian Carroll. All Rights Reserved.

#include "Player/AnimNotify_CraftVisibility.h"
#include "Player/CraftingComponent.h"
#include "Components/SkeletalMeshComponent.h"

void UAnimNotify_CraftVisibility::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp) return;

	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	UCraftingComponent* Crafting = Owner->FindComponentByClass<UCraftingComponent>();
	if (!Crafting) return;

	Crafting->NotifyCraftVisibility(Hand, Target, bVisible, bSwapToThis);
}

FString UAnimNotify_CraftVisibility::GetNotifyName_Implementation() const
{
	const TCHAR* HandName = TEXT("None");
	if (Hand == EHand::Left) HandName = TEXT("L");
	else if (Hand == EHand::Right) HandName = TEXT("R");

	const TCHAR* TargetName = (Target == ECraftVisibilityTarget::Presentation)
		? TEXT("Pres")
		: TEXT("Held");

	if (bSwapToThis)
	{
		return FString::Printf(TEXT("CraftVis Swap %s %s"), HandName, TargetName);
	}

	return FString::Printf(TEXT("CraftVis %s %s %s"),
		HandName,
		bVisible ? TEXT("Show") : TEXT("Hide"),
		TargetName);
}
