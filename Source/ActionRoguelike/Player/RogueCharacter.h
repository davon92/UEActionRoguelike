// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RogueCharacter.generated.h"

class ARogueProjectile;
class ARogueProjectileMagic;
class ARogueProjectileBlackHole;
class ARogueProjectileTeleport;
struct FInputActionInstance;
struct FInputActionValue;
class UInputAction;
class USpringArmComponent;
class UCameraComponent;
class UAnimMontage;
class UNiagaraSystem;
class USoundBase;
class URogueActionSystemComponent;

UCLASS()
class ACTIONROGUELIKE_API ARogueCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ARogueCharacter();

protected:

	UPROPERTY(EditDefaultsOnly,Category = "PrimaryAttack")
	TSubclassOf<ARogueProjectileMagic> MagicProjectileClass;
	
	UPROPERTY(EditDefaultsOnly,Category = "SecondaryAttack")
	TSubclassOf<ARogueProjectileBlackHole> BlackholeProjectileClass;
	
	UPROPERTY(EditDefaultsOnly,Category = "TertiaryAttack")
	TSubclassOf<ARogueProjectileTeleport> TeleportProjectileClass;
	
	UPROPERTY(VisibleAnywhere, Category = "PrimaryAttack")
	FName MuzzleSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category ="PrimaryAttack")
	TObjectPtr<UAnimMontage> AttackMontage;
	
	UPROPERTY(EditDefaultsOnly, Category ="PrimaryAttack")
	TObjectPtr<UNiagaraSystem>CastingEffect;
	
	UPROPERTY(EditDefaultsOnly, Category ="PrimaryAttack")
	TObjectPtr<USoundBase> CastingSound;
	
	UPROPERTY(EditDefaultsOnly,Category = "Input")
	TObjectPtr<UInputAction> Input_Move;
	
	UPROPERTY(EditDefaultsOnly,Category = "Input")
	TObjectPtr<UInputAction> Input_Look;
	
	UPROPERTY(EditDefaultsOnly,Category = "Input")
	TObjectPtr<UInputAction> Input_PrimaryAttack;
	
	UPROPERTY(EditDefaultsOnly,Category = "Input")
	TObjectPtr<UInputAction> Input_SecondaryAttack;
	
	UPROPERTY(EditDefaultsOnly,Category = "Input")
	TObjectPtr<UInputAction> Input_TertiaryAttack;
	
	UPROPERTY(EditDefaultsOnly,Category = "Input")
	TObjectPtr<UInputAction> Input_Jump;
	
	UPROPERTY(VisibleAnywhere, Category ="Components")
	TObjectPtr<UCameraComponent> CameraComponent; 
	
	UPROPERTY(VisibleAnywhere, Category ="Components")
	TObjectPtr<USpringArmComponent> SpringArmComponent;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category ="Components")
	TObjectPtr<URogueActionSystemComponent> ActionSystemComponent;
	
	UPROPERTY(VisibleAnywhere,Category = "Delay")
	float AttackDelayTime = 0.2f;
	UPROPERTY(EditDefaultsOnly,Category = "Death")
	TObjectPtr<UAnimMontage> DeathMontage;

public:


	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void Move(const FInputActionValue &InValue);
	void Look(const FInputActionInstance &InValue);
	void PrimaryAttack();
	void SecondaryAttack();
	void PlayAttackAnimation();
	void TertiaryAttack();
	virtual void Jump() override;
	UFUNCTION()
	void PrimaryAttackTimerElapsed(UClass* Projectile);
	UFUNCTION()
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	UFUNCTION()
	void OnHealthChanged(float NewHealth, float OldHealth);
	virtual void PostInitializeComponents() override;
};
