// Copyright EcoSort: San Juan del Rio. Todos los derechos reservados.

#include "EcoSortInteractionComponent.h"
#include "EcoSortResiduo.h"
#include "EcoSortBote.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Actor.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"

UEcoSortInteractionComponent::UEcoSortInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	RadioInteraccion = 350.0f;   // Radio amplio y cómodo de recogida (3.5 metros)
	RadioDeposito = 350.0f;      // Radio de entrega a botes
	DistanciaApuntado = 1500.0f; // 15 metros para que el rayo desde la cámara llegue al suelo
	NombreComponenteMano = FName(TEXT("Mano"));
	CapacidadInventario = 3;     // Itzel puede llevar hasta 3 residuos en su mochila
	bOcultarAlGuardar = true;    // Oculta el objeto 3D para que no atraviese a Itzel
}

void UEcoSortInteractionComponent::BeginPlay()
{
	Super::BeginPlay();
	NotificarInventario();
}

USceneComponent* UEcoSortInteractionComponent::ObtenerComponenteMano() const
{
	AActor* Propietario = GetOwner();
	if (!Propietario)
	{
		return nullptr;
	}

	TArray<USceneComponent*> ComponentesEscena;
	Propietario->GetComponents<USceneComponent>(ComponentesEscena);

	for (USceneComponent* Comp : ComponentesEscena)
	{
		if (Comp && (Comp->GetFName() == NombreComponenteMano || Comp->ComponentHasTag(NombreComponenteMano)))
		{
			return Comp;
		}
	}

	return Propietario->GetRootComponent();
}

AEcoSortResiduo* UEcoSortInteractionComponent::GetResiduoCargado() const
{
	if (InventarioResiduos.Num() > 0)
	{
		return InventarioResiduos.Last();
	}
	return nullptr;
}

TArray<EEcoTipoResiduo> UEcoSortInteractionComponent::GetTiposEnInventario() const
{
	TArray<EEcoTipoResiduo> Tipos;
	for (AEcoSortResiduo* Residuo : InventarioResiduos)
	{
		if (IsValid(Residuo))
		{
			Tipos.Add(Residuo->GetTipoResiduo());
		}
	}
	return Tipos;
}

FText UEcoSortInteractionComponent::GetTextoInventario() const
{
	if (InventarioResiduos.Num() == 0)
	{
		return FText::FromString(FString::Printf(TEXT("Mochila (0/%d): Vacía"), CapacidadInventario));
	}

	TArray<FString> Nombres;
	for (AEcoSortResiduo* Residuo : InventarioResiduos)
	{
		if (!IsValid(Residuo))
		{
			continue;
		}

		switch (Residuo->GetTipoResiduo())
		{
		case EEcoTipoResiduo::PET:
			Nombres.Add(TEXT("PET (Azul)"));
			break;
		case EEcoTipoResiduo::Lata:
			Nombres.Add(TEXT("Lata (Amarillo)"));
			break;
		case EEcoTipoResiduo::Papel:
			Nombres.Add(TEXT("Papel (Rojo)"));
			break;
		case EEcoTipoResiduo::Neumatico:
			Nombres.Add(TEXT("Neumático"));
			break;
		case EEcoTipoResiduo::Vidrio:
			Nombres.Add(TEXT("Vidrio"));
			break;
		default:
			Nombres.Add(TEXT("Residuo"));
			break;
		}
	}

	const FString Lista = FString::Join(Nombres, TEXT(" | "));
	return FText::FromString(FString::Printf(TEXT("Mochila (%d/%d): %s"), InventarioResiduos.Num(), CapacidadInventario, *Lista));
}

void UEcoSortInteractionComponent::NotificarInventario() const
{
	OnInventarioCambiado.Broadcast(GetTiposEnInventario(), CapacidadInventario, GetTextoInventario());
}

AEcoSortResiduo* UEcoSortInteractionComponent::BuscarResiduoObjetivo() const
{
	AActor* Propietario = GetOwner();
	UWorld* World = GetWorld();
	if (!Propietario || !World)
	{
		return nullptr;
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0);
	FVector CamLoc = Propietario->GetActorLocation() + FVector(0.0f, 0.0f, 50.0f);
	FRotator CamRot = Propietario->GetActorRotation();

	if (PC && PC->PlayerCameraManager)
	{
		CamLoc = PC->PlayerCameraManager->GetCameraLocation();
		CamRot = PC->PlayerCameraManager->GetCameraRotation();
	}

	const FVector CamDir = CamRot.Vector();

	// 1. Rayo asistido (SphereTrace) hacia el centro de la mira
	FHitResult Hit;
	const FVector TraceEnd = CamLoc + (CamDir * DistanciaApuntado);
	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(EcoSortAimTrace), false, Propietario);

	if (World->SweepSingleByChannel(Hit, CamLoc, TraceEnd, FQuat::Identity, ECC_WorldDynamic, FCollisionShape::MakeSphere(40.0f), TraceParams))
	{
		if (AEcoSortResiduo* ResiduoHit = Cast<AEcoSortResiduo>(Hit.GetActor()))
		{
			if (!ResiduoHit->EstaCargado())
			{
				return ResiduoHit;
			}
		}
	}

	// 2. Si el rayo central no impactó directo, buscar por proximidad y ángulo de visión
	TArray<AActor*> ResiduosEnMundo;
	UGameplayStatics::GetAllActorsOfClass(World, AEcoSortResiduo::StaticClass(), ResiduosEnMundo);

	const FVector PosJugador = Propietario->GetActorLocation();
	const float RadioAlCuadrado = FMath::Square(RadioInteraccion);

	AEcoSortResiduo* MejorResiduo = nullptr;
	float MejorScore = -1.0f;

	for (AActor* Actor : ResiduosEnMundo)
	{
		AEcoSortResiduo* Residuo = Cast<AEcoSortResiduo>(Actor);
		if (!Residuo || Residuo->EstaCargado())
		{
			continue;
		}

		FVector HaciaResiduo = Residuo->GetActorLocation() - PosJugador;
		HaciaResiduo.Z *= 0.3f; // Menos peso a la altura para recoger fácil del piso
		const float DistanciaSq = HaciaResiduo.SizeSquared();

		if (DistanciaSq <= RadioAlCuadrado)
		{
			HaciaResiduo.Normalize();
			const float Alineacion = FMath::Max(0.05f, FVector::DotProduct(CamDir, HaciaResiduo));
			const float Score = Alineacion / (DistanciaSq + 1.0f);

			if (Score > MejorScore)
			{
				MejorScore = Score;
				MejorResiduo = Residuo;
			}
		}
	}

	return MejorResiduo;
}

AEcoSortBote* UEcoSortInteractionComponent::BuscarBoteObjetivo() const
{
	AActor* Propietario = GetOwner();
	UWorld* World = GetWorld();
	if (!Propietario || !World)
	{
		return nullptr;
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0);
	FVector CamLoc = Propietario->GetActorLocation() + FVector(0.0f, 0.0f, 50.0f);
	FRotator CamRot = Propietario->GetActorRotation();

	if (PC && PC->PlayerCameraManager)
	{
		CamLoc = PC->PlayerCameraManager->GetCameraLocation();
		CamRot = PC->PlayerCameraManager->GetCameraRotation();
	}

	const FVector CamDir = CamRot.Vector();

	// 1. Rayo hacia el contenedor que enfoca la mira
	FHitResult Hit;
	const FVector TraceEnd = CamLoc + (CamDir * DistanciaApuntado);
	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(EcoSortBoteTrace), false, Propietario);

	if (World->SweepSingleByChannel(Hit, CamLoc, TraceEnd, FQuat::Identity, ECC_WorldDynamic, FCollisionShape::MakeSphere(60.0f), TraceParams))
	{
		if (AEcoSortBote* BoteHit = Cast<AEcoSortBote>(Hit.GetActor()))
		{
			return BoteHit;
		}
	}

	// 2. Por proximidad al contenedor más cercano
	TArray<AActor*> BotesEnMundo;
	UGameplayStatics::GetAllActorsOfClass(World, AEcoSortBote::StaticClass(), BotesEnMundo);

	const FVector PosJugador = Propietario->GetActorLocation();
	const float RadioAlCuadrado = FMath::Square(RadioDeposito);

	AEcoSortBote* MejorBote = nullptr;
	float MenorDistanciaSq = RadioAlCuadrado;

	for (AActor* Actor : BotesEnMundo)
	{
		AEcoSortBote* Bote = Cast<AEcoSortBote>(Actor);
		if (!Bote)
		{
			continue;
		}

		const float DistanciaSq = FVector::DistSquared(PosJugador, Bote->GetActorLocation());
		if (DistanciaSq <= MenorDistanciaSq)
		{
			MenorDistanciaSq = DistanciaSq;
			MejorBote = Bote;
		}
	}

	return MejorBote;
}

bool UEcoSortInteractionComponent::TryInteract()
{
	// Limpiar referencias inválidas por si acaso
	InventarioResiduos.RemoveAll([](AEcoSortResiduo* Item) { return !IsValid(Item); });

	// -------------------------------------------------------------
	// CASO 1: Si estamos cerca/apuntando a un bote y llevamos residuos -> Depositar
	// -------------------------------------------------------------
	if (InventarioResiduos.Num() > 0)
	{
		AEcoSortBote* BoteObjetivo = BuscarBoteObjetivo();
		if (BoteObjetivo)
		{
			// Buscar primero un residuo en la mochila que sí corresponda a este bote
			int32 IndiceADepositar = INDEX_NONE;
			for (int32 i = 0; i < InventarioResiduos.Num(); ++i)
			{
				if (BoteObjetivo->AceptaTipo(InventarioResiduos[i]->GetTipoResiduo()))
				{
					IndiceADepositar = i;
					break;
				}
			}

			// Si ninguno coincide con el bote, depositar el último para registrar el error
			if (IndiceADepositar == INDEX_NONE)
			{
				IndiceADepositar = InventarioResiduos.Num() - 1;
			}

			AEcoSortResiduo* ResiduoADepositar = InventarioResiduos[IndiceADepositar];
			InventarioResiduos.RemoveAt(IndiceADepositar);

			BoteObjetivo->Depositar(ResiduoADepositar);
			NotificarInventario();
			return true;
		}
	}

	// -------------------------------------------------------------
	// CASO 2: Si hay espacio en la mochila -> Recoger residuo del suelo
	// -------------------------------------------------------------
	if (InventarioResiduos.Num() < CapacidadInventario)
	{
		AEcoSortResiduo* ResiduoObjetivo = BuscarResiduoObjetivo();
		if (ResiduoObjetivo)
		{
			USceneComponent* Mano = ObtenerComponenteMano();
			if (!Mano)
			{
				return false;
			}

			ResiduoObjetivo->Recoger(Mano);
			if (bOcultarAlGuardar)
			{
				ResiduoObjetivo->SetActorHiddenInGame(true);
			}

			InventarioResiduos.Add(ResiduoObjetivo);
			NotificarInventario();
			return true;
		}
	}

	// -------------------------------------------------------------
	// CASO 3: Mochila llena y sin bote cerca -> Soltar el último residuo
	// -------------------------------------------------------------
	if (InventarioResiduos.Num() >= CapacidadInventario)
	{
		AEcoSortResiduo* Ultimo = InventarioResiduos.Pop();
		if (Ultimo)
		{
			Ultimo->Soltar();
			NotificarInventario();
			return true;
		}
	}

	return false;
}
