#include "GrapplingHookTarget.h"



AGrapplingHookTarget::AGrapplingHookTarget()
{
	PrimaryActorTick.bCanEverTick = false;


	// 메시 설정
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM(TEXT("StaticMesh'/Game/MyFolder/GrapplingHook/GrapplingHookMeshTmp.GrapplingHookMeshTmp'"));
	if (SM.Succeeded())
	{
		Mesh->SetStaticMesh(SM.Object);
		Mesh->SetCollisionProfileName(TEXT("NoCollision"));
		Mesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	}

	RootComponent = Mesh;

	// 콜리전 설정
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	CollisionComponent->InitSphereRadius(150.0f); // 100.0f으로 오래 설정 함
	CollisionComponent->SetupAttachment(RootComponent);

	// 소켓 정보 가져오기
	if (Mesh != nullptr)
	{
		if (Mesh->DoesSocketExist(TEXT("Socket_Center")) == true)
		{
			Socket_Center = Mesh->GetSocketByName(TEXT("Socket_Center"));
		}
	}
}

void AGrapplingHookTarget::BeginPlay()
{
	Super::BeginPlay();	
}

void AGrapplingHookTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

