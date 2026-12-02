// Copyright EcoSort: San Juan del Rio. Todos los derechos reservados.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EcoSortTipos.h"
#include "EcoSortInteractionComponent.generated.h"

class AEcoSortResiduo;
class AEcoSortBote;
class USceneComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnInventarioCambiado, const TArray<EEcoTipoResiduo>&, TiposEnInventario, int32, CapacidadMaxima, const FText&, TextoResumen);

/**
 * Componente de interacción e inventario para el personaje jugador (Itzel).
 * Permite guardar residuos en una mochila (ocultándolos visualmente para que no
 * atraviesen al personaje) y depositarlos inteligentemente en los contenedores.
 */
UCLASS(ClassGroup = (EcoSort), meta = (BlueprintSpawnableComponent))
class ECOSORT_API UEcoSortInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEcoSortInteractionComponent();

protected:
	virtual void BeginPlay() override;

	/** Radio máximo en centímetros para detectar y recoger un residuo del suelo */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Interaccion")
	float RadioInteraccion;

	/** Radio máximo en centímetros para detectar un contenedor de reciclaje y depositar */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Interaccion")
	float RadioDeposito;

	/** Distancia máxima del rayo de apuntado desde la cámara hacia el centro de la mira */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Interaccion")
	float DistanciaApuntado;

	/** Nombre del componente de escena en el personaje donde se ancla el residuo */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Interaccion")
	FName NombreComponenteMano;

	/** Cantidad máxima de residuos que Itzel puede cargar a la vez en su mochila */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Inventario", meta = (ClampMin = "1", ClampMax = "10"))
	int32 CapacidadInventario;

	/** Si es true, oculta el objeto 3D al recogerlo para guardarlo en el inventario sin atravesar al personaje */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EcoSort|Inventario")
	bool bOcultarAlGuardar;

	/** Lista de residuos guardados actualmente en la mochila de Itzel */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "EcoSort|Inventario")
	TArray<TObjectPtr<AEcoSortResiduo>> InventarioResiduos;

	/** Busca el componente de escena "Mano" en el actor propietario */
	USceneComponent* ObtenerComponenteMano() const;

	/** Encuentra el residuo al que está apuntando la mira o el más cercano al frente */
	AEcoSortResiduo* BuscarResiduoObjetivo() const;

	/** Encuentra el contenedor al que está apuntando la mira o el más cercano */
	AEcoSortBote* BuscarBoteObjetivo() const;

	/** Emite el evento de actualización del inventario para la UI */
	void NotificarInventario() const;

public:
	/** Evento disparado cada vez que Itzel recoge o deposita un residuo */
	UPROPERTY(BlueprintAssignable, Category = "EcoSort|Eventos")
	FOnInventarioCambiado OnInventarioCambiado;

	/**
	 * Acción principal de interacción invocada al presionar la tecla E:
	 * 1. Si hay un bote enfocado/cercano y hay residuos en el inventario: deposita el residuo compatible (o el último si no hay compatible).
	 * 2. Si hay espacio en el inventario y un residuo cerca: lo guarda en la mochila.
	 * @return true si se realizó una acción con éxito.
	 */
	UFUNCTION(BlueprintCallable, Category = "EcoSort|Interaccion")
	bool TryInteract();

	/** Indica si Itzel tiene al menos un residuo en su inventario */
	UFUNCTION(BlueprintPure, Category = "EcoSort|Inventario")
	bool TieneResiduo() const { return InventarioResiduos.Num() > 0; }

	/** Devuelve el último residuo recogido (o nullptr si el inventario está vacío) */
	UFUNCTION(BlueprintPure, Category = "EcoSort|Inventario")
	AEcoSortResiduo* GetResiduoCargado() const;

	/** Devuelve la lista de tipos de residuos que lleva Itzel actualmente */
	UFUNCTION(BlueprintPure, Category = "EcoSort|Inventario")
	TArray<EEcoTipoResiduo> GetTiposEnInventario() const;

	/** Devuelve un texto listo para mostrar en el HUD (ej. "Mochila (2/3): PET | Lata") */
	UFUNCTION(BlueprintPure, Category = "EcoSort|Inventario")
	FText GetTextoInventario() const;

	/** Capacidad máxima configurada para la mochila */
	UFUNCTION(BlueprintPure, Category = "EcoSort|Inventario")
	int32 GetCapacidadInventario() const { return CapacidadInventario; }
};
