// Fill out your copyright notice in the Description page of Project Settings.


#include "RougeItemChest.h"

ARougeItemChest::ARougeItemChest()
{

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled= false;
	BaseMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("BaseMeshComp");
	BaseMeshComponent->SetCollisionProfileName("Interaction");
	RootComponent= BaseMeshComponent;
	LidMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("LidMeshComp");
	LidMeshComponent->SetCollisionProfileName("NoCollision");
	LidMeshComponent->SetupAttachment(BaseMeshComponent);
}


void ARougeItemChest::Interact_Implementation()
{
	SetActorTickEnabled(true);
}

void ARougeItemChest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CurrentLidPitch= FMath::FInterpConstantTo(CurrentLidPitch, TargetPitch, DeltaTime, AnimationSpeed);
	LidMeshComponent->SetRelativeRotation(FRotator(CurrentLidPitch, 0.0f, 0.0f));
	if (FMath::IsNearlyEqual(CurrentLidPitch, TargetPitch))
	{
		// Animation Complete
		SetActorTickEnabled(false);
		ChestAnimationComplete();
	}
}

