// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueInteractionComponent.h"

#include "ActionRoguelike/RogueGameTypes.h"
#include "ActionRoguelike/Core/RogueInteractionInterface.h"
#include "Engine/OverlapResult.h"


URogueInteractionComponent::URogueInteractionComponent()
{

	PrimaryComponentTick.bCanEverTick = true;

}

void URogueInteractionComponent::Interact()
{
	if (InteractActor)
	{
		IRogueInteractionInterface::Execute_Interact(InteractActor);
	}
}


void URogueInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	APlayerController* PC = CastChecked<APlayerController>(GetOwner());
	FVector Center = PC->GetPawn()->GetActorLocation();
	ECollisionChannel CollisionChannel = COLLISION_INTERACTION;
	FCollisionShape Shape;
	Shape.SetSphere(InteractionRadius);
	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByChannel(Overlaps,Center,FQuat::Identity,CollisionChannel,Shape);
	DrawDebugSphere(GetWorld(),Center,InteractionRadius,32,FColor::White);
	float HighestDotResult = -1.0f;
	AActor* BestActor = nullptr;
	for (FOverlapResult& Overlap : Overlaps)
	{
		FVector OverlapLocation = Overlap.GetActor()->GetActorLocation();
		DrawDebugBox(GetWorld(),OverlapLocation,FVector(50.0f),FColor::Red);
		FVector OverlapDirection = (OverlapLocation-Center).GetSafeNormal();
		float DotResult = FVector::DotProduct(OverlapDirection,PC->GetControlRotation().Vector());
		FString DebugString = FString::Printf(TEXT("DOT: %f"),DotResult);
		DrawDebugString(GetWorld(),OverlapLocation,DebugString,nullptr,FColor::White,0.0f,true);
		if (DotResult > HighestDotResult)
		{
			BestActor = Overlap.GetActor();
			HighestDotResult = DotResult;
		}
	}
	
	if (BestActor != nullptr)
	{
		DrawDebugBox(GetWorld(),BestActor->GetActorLocation(),FVector(60.0f),FColor::Green);
	}
	
	InteractActor = BestActor;
}

