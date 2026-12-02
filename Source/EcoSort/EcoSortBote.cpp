// Copyright EcoSort: San Juan del Rio. Todos los derechos reservados.

#include "EcoSortBote.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "EcoSortResiduo.h"
#include "EcoSortGameState.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

AEcoSortBote::AEcoSortBote()
{
	PrimaryActorTick.bCanEverTick = true;

	// Componente de malla visual principal
	MallaBote = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaBote"));
	RootComponent = MallaBote;
	MallaBote->SetCollisionProfileName(TEXT("BlockAll"));

	// Caja de interacción para el depósito (zona sensible al jugador)
	ZonaDeposito = CreateDefaultSubobject<UBoxComponent>(TEXT("ZonaDeposito"));
	ZonaDeposito->SetupAttachment(RootComponent);
	ZonaDeposito->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f));
	ZonaDeposito->SetCollisionProfileName(TEXT("Trigger"));
	ZonaDeposito->SetGenerateOverlapEvents(true);

	// Letrero flotante sobre el bote
	TextoFlotante = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TextoFlotante"));
	TextoFlotante->SetupAttachment(RootComponent);
	TextoFlotante->SetRelativeLocation(FVector(0.0f, 0.0f, 155.0f));
	TextoFlotante->SetUsingAbsoluteScale(true); // No se deforma aunque el bote tenga escala custom
	TextoFlotante->SetHorizontalAlignment(EHTA_Center);
	TextoFlotante->SetVerticalAlignment(EVRTA_TextCenter);
	TextoFlotante->SetWorldSize(28.0f);

	NombreContenedor = FText::FromString(TEXT("Contenedor"));
	ColorTextoFlotante = FColor::White;
}

void AEcoSortBote::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (TextoFlotante)
	{
		TextoFlotante->SetText(NombreContenedor);
		TextoFlotante->SetTextRenderColor(ColorTextoFlotante);
	}
}

void AEcoSortBote::BeginPlay()
{
	Super::BeginPlay();

	if (TextoFlotante)
	{
		TextoFlotante->SetText(NombreContenedor);
		TextoFlotante->SetTextRenderColor(ColorTextoFlotante);
	}
}

void AEcoSortBote::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Girar suavemente el letrero hacia la cámara del jugador para leerlo siempre de frente
	if (TextoFlotante && GetWorld())
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PC && PC->PlayerCameraManager)
		{
			const FVector CamLoc = PC->PlayerCameraManager->GetCameraLocation();
			const FVector TextLoc = TextoFlotante->GetComponentLocation();
			FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(TextLoc, CamLoc);
			LookAtRot.Pitch = 0.0f;
			LookAtRot.Roll = 0.0f;
			TextoFlotante->SetWorldRotation(LookAtRot);
		}
	}
}

bool AEcoSortBote::AceptaTipo(EEcoTipoResiduo Tipo) const
{
	return TiposAceptados.Contains(Tipo);
}

bool AEcoSortBote::Depositar(AEcoSortResiduo* Residuo)
{
	if (!Residuo)
	{
		return false;
	}

	AEcoSortGameState* GameState = GetWorld() ? GetWorld()->GetGameState<AEcoSortGameState>() : nullptr;
	const bool bEsCorrecto = AceptaTipo(Residuo->GetTipoResiduo());

	if (bEsCorrecto)
	{
		// Acierto: registrar en GameState
		if (GameState)
		{
			GameState->RegistrarAcierto();
		}

		// Disparar evento para partículas o sonido
		OnDepositoResultado.Broadcast(this, true);

		// Destruir el residuo del mundo (ha sido reciclado con éxito)
		Residuo->Destroy();
		return true;
	}
	else
	{
		// Error: registrar penalización en GameState
		if (GameState)
		{
			GameState->RegistrarError();
		}

		// Disparar evento de error
		OnDepositoResultado.Broadcast(this, false);

		// Regresar el residuo al suelo con física reactivada
		Residuo->Soltar();
		return false;
	}
}
