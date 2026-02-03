// Fill out your copyright notice in the Description page of Project Settings.


#include "ExplodingBarrel.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/AudioComponent.h"
#include "Engine/DamageEvents.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/MapErrors.h"
#include "PhysicsEngine/RadialForceComponent.h"


// Sets default values
AExplodingBarrel::AExplodingBarrel()
{
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComp"));
	StaticMeshComp->SetupAttachment(RootComponent);
	
	LoopedNiagraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LoopedNiagaraComp"));
	LoopedNiagraComponent->SetupAttachment(StaticMeshComp);
	LoopedNiagraComponent->SetAutoActivate(false);
	
	LoopedAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("LoopedAudioComp"));
	LoopedAudioComponent->SetupAttachment(StaticMeshComp);
	LoopedAudioComponent->SetAutoActivate(false);
	
	RadialForceComponent = CreateDefaultSubobject<URadialForceComponent>(TEXT("RadialForceComp"));
	RadialForceComponent->SetupAttachment(StaticMeshComp);
	RadialForceComponent->ImpulseStrength = 2000;
	RadialForceComponent->ForceStrength = 2000;
	RadialForceComponent->Radius = 2000;
	RadialForceComponent->DestructibleDamage = 100;
}

void AExplodingBarrel::ExplosionTimerElapsed()
{
	LoopedNiagraComponent->SetActive(false);
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,ExplosionEffect,GetActorLocation());
	UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, GetActorLocation(),FRotator::ZeroRotator);
	RadialForceComponent->FireImpulse();
	
	float BaseDamage = 100.0f;
	FVector Origin = GetActorLocation(); // Or the location of your RadialForceComponent
	float DamageRadius = 500.0f; // Use the same radius as your RadialForceComponent for consistency
	TArray<AActor*> IgnoreActors;
	// Add the damage causer/owner to the ignore list to prevent self-damage
	IgnoreActors.Add(this); 
	
	UGameplayStatics::ApplyRadialDamage(GetWorld(),BaseDamage,Origin,DamageRadius,UDamageType::StaticClass(),IgnoreActors, this,GetInstigatorController(), true, ECollisionChannel::ECC_Visibility);
	Destroy();
}

float AExplodingBarrel::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	SetCanBeDamaged(false);
	LoopedAudioComponent->Play();
	LoopedNiagraComponent->SetActive(true);
	FTimerHandle ExplosionDelayTimerHandle;
	GetWorldTimerManager().SetTimer(ExplosionDelayTimerHandle, this, &AExplodingBarrel::ExplosionTimerElapsed,ExplosionDelayTime);
	return 0;
}

