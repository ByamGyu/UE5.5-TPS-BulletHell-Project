#include "GrapplingHook.h"



AGrapplingHook::AGrapplingHook()
{
	PrimaryActorTick.bCanEverTick = false;


	SMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM(TEXT("StaticMesh'/Game/MyFolder/GrapplingHook/GrapplingHookMesh.GrapplingHookMesh'"));
	if (SM.Succeeded())
	{
		SMesh->SetStaticMesh(SM.Object);
		SMesh->SetCollisionProfileName(TEXT("NoCollision"));
		RootComponent = SMesh;
	}

	// 크기 조절
	SetActorScale3D(FVector(1.0f, 1.0f, 1.0f));
}

void AGrapplingHook::BeginPlay()
{
	Super::BeginPlay();	
}

void AGrapplingHook::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UStaticMeshComponent* AGrapplingHook::GetMesh()
{
	if (SMesh != nullptr) return SMesh;

	return nullptr;
}