// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActionRoguelike/Core/RogueInteractionInterface.h"
#include "GameFramework/Actor.h"
#include "RougeItemChest.generated.h"

class UStaticMeshComponent;
UCLASS()
class ACTIONROGUELIKE_API ARougeItemChest : public AActor, public IRogueInteractionInterface
{
	GENERATED_BODY()


protected:
	UPROPERTY(VisibleAnywhere, Category = "Component")
	TObjectPtr<UStaticMeshComponent> LidMeshComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Component")
	TObjectPtr<UStaticMeshComponent> BaseMeshComponent;
	UPROPERTY(EditAnywhere, Category = "Animation")
	float AnimationSpeed = 50.0f;
	UPROPERTY(EditAnywhere, Category = "Animation")
	float TargetPitch = 120.0f;
	UPROPERTY(EditAnywhere, Category = "Animation")
	float CurrentLidPitch = 0.0f;
	UFUNCTION(BlueprintImplementableEvent)
	void ChestAnimationComplete();

public:
	virtual void Interact_Implementation() override;

	virtual void Tick(float DeltaTime) override;
	
	ARougeItemChest();
};
