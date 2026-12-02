// Copyright EcoSort: San Juan del Rio. Todos los derechos reservados.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EcoSortCorriente.generated.h"

class UBoxComponent;
class UArrowComponent;

/**
 * Actor que simula la corriente del río en el Nivel 2.
 * Todo residuo (AEcoSortResiduo) que entre en ZonaCorriente será empujado
 * continuamente en la dirección de la flecha del actor mientras no sea recogido.
 */
UCLASS(Blueprintable)
class ECOSORT_API AEcoSortCorriente : public AActor
{
	GENERATED_BODY()

public:
	AEcoSortCorriente();

protected:
	virtual void BeginPlay() override;

	/** Volumen que delimita el área del río con corriente */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "EcoSort|Componentes")
	TObjectPtr<UBoxComponent> ZonaCorriente;

	/** Flecha visual en el editor para indicar hacia dónde fluye el agua */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "EcoSort|Componentes")
	TObjectPtr<UArrowComponent> FlechaDireccion;

	/** Velocidad de arrastre sobre los residuos en cm/s */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Corriente", meta = (ClampMin = "10.0", UIMin = "10.0"))
	float VelocidadCorriente;

	/** Fuerza adicional hacia arriba para ayudar a que los residuos floten sobre el agua */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Corriente")
	float FuerzaFlotacion;

	/** Activa o desactiva la corriente */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Corriente")
	bool bCorrienteActiva;

public:
	virtual void Tick(float DeltaTime) override;

	/** Activa o detiene la corriente en tiempo de ejecución */
	UFUNCTION(BlueprintCallable, Category = "EcoSort|Corriente")
	void SetCorrienteActiva(bool bActiva) { bCorrienteActiva = bActiva; }
};
