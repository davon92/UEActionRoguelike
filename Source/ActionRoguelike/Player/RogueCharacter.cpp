// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueCharacter.h"

#include "EnhancedInputComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "ActionRoguelike/ActionSystem/RogueActionSystemComponent.h"
#include "ActionRoguelike/Projectiles/RogueProjectile.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ARogueCharacter::ARogueCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->bUsePawnControlRotation = true;
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComponent->SetupAttachment(SpringArmComponent);
	ActionSystemComponent = CreateDefaultSubobject<URogueActionSystemComponent>(TEXT("ActionSystemComp"));
	MuzzleSocketName = "Muzzle_01";

}

// Called to bind functionality to input
void ARogueCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	EnhancedInput->BindAction(Input_Move,ETriggerEvent::Triggered,this, &ARogueCharacter::Move);
	EnhancedInput->BindAction(Input_Look,ETriggerEvent::Triggered,this, &ARogueCharacter::Look);
	EnhancedInput->BindAction(Input_PrimaryAttack,ETriggerEvent::Triggered,this, &ARogueCharacter::PrimaryAttack);
	EnhancedInput->BindAction(Input_SecondaryAttack,ETriggerEvent::Triggered,this, &ARogueCharacter::SecondaryAttack);
	EnhancedInput->BindAction(Input_TertiaryAttack,ETriggerEvent::Triggered,this, &ARogueCharacter::TertiaryAttack);
	EnhancedInput->BindAction(Input_Jump,ETriggerEvent::Triggered,this, &ARogueCharacter::Jump);
}

void ARogueCharacter::Move(const FInputActionValue &InValue)
{
	FVector2D InputValue = InValue.Get<FVector2D>();

	FRotator ControlRot = GetControlRotation();
	ControlRot.Pitch = 0.0f;
	AddMovementInput(ControlRot.Vector(),InputValue.X);
	
	FVector RightDirection = ControlRot.RotateVector(FVector::RightVector);
	AddMovementInput(RightDirection,InputValue.Y);
}

void ARogueCharacter::Look(const FInputActionInstance &InValue)
{
	FVector2D InputValue = InValue.GetValue().Get<FVector2D>();
	AddControllerPitchInput(InputValue.Y);
	AddControllerYawInput(InputValue.X);
}

void ARogueCharacter::Jump()
{
	Super::Jump();
}

void ARogueCharacter::PlayAttackAnimation()
{
	PlayAnimMontage(AttackMontage);
	UNiagaraFunctionLibrary::SpawnSystemAttached(CastingEffect,GetMesh(),MuzzleSocketName,FVector::ZeroVector,FRotator::ZeroRotator, EAttachLocation::Type::SnapToTarget,true);
	UGameplayStatics::PlaySound2D(this, CastingSound);
}

void ARogueCharacter::PrimaryAttack()
{
	PlayAttackAnimation();
	
	FTimerDelegate Delegate; // Delegate to bind function with parameters
	Delegate.BindUFunction(this, "PrimaryAttackTimerElapsed", MagicProjectileClass);
	
	FTimerHandle AttackTimerHandle;
	GetWorldTimerManager().SetTimer(AttackTimerHandle, Delegate,AttackDelayTime,false);
}

void ARogueCharacter::SecondaryAttack()
{
	PlayAttackAnimation();
	
	FTimerDelegate Delegate; // Delegate to bind function with parameters
	Delegate.BindUFunction(this, "PrimaryAttackTimerElapsed", BlackholeProjectileClass);
	
	FTimerHandle AttackTimerHandle;
	GetWorldTimerManager().SetTimer(AttackTimerHandle, Delegate,AttackDelayTime,false);
}

void ARogueCharacter::TertiaryAttack()
{
	PlayAttackAnimation();
	
	FTimerDelegate Delegate; // Delegate to bind function with parameters
	Delegate.BindUFunction(this, "PrimaryAttackTimerElapsed", TeleportProjectileClass);
	
	FTimerHandle AttackTimerHandle;
	GetWorldTimerManager().SetTimer(AttackTimerHandle, Delegate,AttackDelayTime,false);
}

void ARogueCharacter::PrimaryAttackTimerElapsed(UClass* Projectile)
{
	FVector SpawnLocation = GetMesh()->GetSocketLocation(MuzzleSocketName);
	FRotator SpawnRotation = GetControlRotation();
	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* NewProjectile = GetWorld()->SpawnActor<ARogueProjectile>(Projectile,SpawnLocation,SpawnRotation,SpawnParams);
	MoveIgnoreActorAdd(NewProjectile);
}

float ARogueCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,class AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	ActionSystemComponent->ApplyHealthChange(-DamageAmount);
	return  ActualDamage;
}

void ARogueCharacter::OnHealthChanged(float NewHealth, float OldHealth)
{
	if (FMath::IsNearlyZero(NewHealth))
	{
		DisableInput(nullptr);
		GetMovementComponent()->StopMovementImmediately();
		PlayAnimMontage(DeathMontage);
	}
}

void ARogueCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	ActionSystemComponent->OnHealthChanged.AddDynamic(this, &ARogueCharacter::OnHealthChanged);
}


