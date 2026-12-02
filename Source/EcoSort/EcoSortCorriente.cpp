// Copyright EcoSort: San Juan del Rio. Todos los derechos reservados.

#include "EcoSortCorriente.h"
#include "EcoSortResiduo.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/StaticMeshComponent.h"

AEcoSortCorriente::AEcoSortCorriente()
{
	PrimaryActorTick.bCanEverTick = true;

	ZonaCorriente = CreateDefaultSubobject<UBoxComponent>(TEXT("ZonaCorriente"));
	RootComponent = ZonaCorriente;
	ZonaCorriente->SetBoxExtent(FVector(1200.0f, 350.0f, 150.0f));
	ZonaCorriente->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	ZonaCorriente->SetGenerateOverlapEvents(true);

	FlechaDireccion = CreateDefaultSubobject<UArrowComponent>(TEXT("FlechaDireccion"));
	FlechaDireccion->SetupAttachment(RootComponent);
	FlechaDireccion->ArrowSize = 3.0f;
	FlechaDireccion->SetRelativeLocation(FVector(0.0f, 0.0f, 60.0f));

	VelocidadCorriente = 140.0f; // 1.4 metros por segundo
	FuerzaFlotacion = 20.0f;
	bCorrienteActiva = true;
}

void AEcoSortCorriente::BeginPlay()
{
	Super::BeginPlay();
}

void AEcoSortCorriente::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bCorrienteActiva || !ZonaCorriente)
	{
		return;
	}

	TArray<AActor*> ActoresEnAgua;
	ZonaCorriente->GetOverlappingActors(ActoresEnAgua, AEcoSortResiduo::StaticClass());

	if (ActoresEnAgua.Num() == 0)
	{
		return;
	}

	const FVector Direccion = GetActorForwardVector().GetSafeNormal();
	const float NivelAguaZ = GetActorLocation().Z;

	for (AActor* Actor : ActoresEnAgua)
	{
		AEcoSortResiduo* Residuo = Cast<AEcoSortResiduo>(Actor);
		if (!Residuo || Residuo->EstaCargado())
		{
			continue;
		}

		UStaticMeshComponent* Malla = Residuo->GetMallaResiduo();
		if (!Malla || !Malla->IsSimulatingPhysics())
		{
			continue;
		}

		// Mantener velocidad constante de arrastre sobre X/Y
		FVector VelocidadActual = Malla->GetPhysicsLinearVelocity();
		const FVector VelocidadObjetivoXY = Direccion * VelocidadCorriente;

		VelocidadActual.X = FMath::FInterpTo(VelocidadActual.X, VelocidadObjetivoXY.X, DeltaTime, 3.0f);
		VelocidadActual.Y = FMath::FInterpTo(VelocidadActual.Y, VelocidadObjetivoXY.Y, DeltaTime, 3.0f);

		// Suave flotación si el residuo cae por debajo de la superficie del agua
		if (Residuo->GetActorLocation().Z < NivelAguaZ)
		{
			VelocidadActual.Z = FMath::Max(VelocidadActual.Z, FuerzaFlotacion);
		}

		Malla->SetPhysicsLinearVelocity(VelocidadActual);
	}
}
