// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueProjectileTeleport.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/AudioComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ARogueProjectileTeleport::ARogueProjectileTeleport()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	LoopedNiagraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LoopedNiagaraComp"));
	LoopedNiagraComponent->SetupAttachment(SphereComponent);
	LoopedAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("LoopedAudioComp"));
	LoopedAudioComponent->SetupAttachment(SphereComponent);
}

void ARogueProjectileTeleport::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	SphereComponent->OnComponentHit.AddDynamic(this,&ARogueProjectileTeleport::OnActorHit);
	SphereComponent->IgnoreActorWhenMoving(GetInstigator(),true);
}

// Called when the game starts or when spawned
void ARogueProjectileTeleport::BeginPlay()
{
	Super::BeginPlay();
	FTimerHandle ExplosionDelayTimerHandle;
	GetWorldTimerManager().SetTimer(ExplosionDelayTimerHandle, this, &ARogueProjectileTeleport::TeleportTimerElapsed,ActiveTime);
}


void ARogueProjectileTeleport::OnActorHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	Speed = 0;
}

void ARogueProjectileTeleport::TeleportTimerElapsed()
{
	Speed = 0;
	FTimerHandle ExplosionDelayTimerHandle;
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,ExplosionEffect,GetActorLocation());
	UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, GetActorLocation(),FRotator::ZeroRotator);
	GetWorldTimerManager().SetTimer(ExplosionDelayTimerHandle, this, &ARogueProjectileTeleport::Teleport,ActiveTime);
}

void ARogueProjectileTeleport::Teleport()
{
	GetInstigator()->TeleportTo(GetActorLocation(),FRotator::ZeroRotator,false,false);
	Destroy();
}

