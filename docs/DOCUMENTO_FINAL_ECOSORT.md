# Proyecto Final 3er. Parcial — Creación de un Videojuego

**Título del Videojuego:** *EcoSort: San Juan del Río*  
**Asignatura / Grupo:** DS01SV-25 (2026)  
**Docente:** Guillermo Mendoza Hernández  
**Motor y Tecnología:** Unreal Engine 5.8 (Arquitectura Híbrida: C++ + Blueprints + UMG + Python Editor Scripting)  
**Repositorio de Código:** [https://github.com/Edwardo8a/EcoSort](https://github.com/Edwardo8a/EcoSort)

---

## 1. Resumen Ejecutivo y Arquitectura del Proyecto

**EcoSort: San Juan del Río** es un videojuego educativo en tercera persona de limpieza y clasificación ecológica de residuos. El jugador controla a **Itzel**, una voluntaria ambiental encargada de recolectar residuos sólidos dispersos en la orilla y corriente del río, almacenarlos en su mochila (inventario de hasta 3 espacios) y clasificarlos en los contenedores correspondientes para restaurar la salud del ecosistema.

El proyecto combina:
- **Lógica de alto rendimiento en C++** (`Source/EcoSort/`): física, colisiones, inventario, puntuación, delegados reactivos sin *Tick* para la interfaz, spawner, restauración dinámica de materiales y corriente fluvial.
- **Blueprints hijos e interfaces UMG** (`Content/EcoSort/`): herencia de clases C++ hacia Blueprints visuales (`BP_Itzel`, `BP_Bote_*`, `BP_Residuo_*`, `BP_EcoSortSpawner`, `BP_EcoSortRestauracion`, `BP_EcoSortCorriente`, `BP_GameMode_Nivel2`, `WBP_Intro`, `WBP_HUD`, `WBP_Victoria`, `WBP_Derrota`).
- **Bibliotecas y Assets de Fab / Quixel Megascans:** integración y optimización de mallas 3D reales (botellas PET, latas aplastadas, papel/cartón, contenedores con ruedas y personaje femenino con animaciones completas).
- **Automatización con Python en Unreal Editor** (`Scripts/`): generación procedural de los escenarios base y scripts de limpieza de actores.

---

## 2. Descripción de los 2 Niveles Jugables (30%)

### Nivel 1: `Nivel1_OrillaGris`
- **Objetivo:** Clasificar **10 residuos** en los contenedores correctos (**Azul:** Plástico PET, **Amarillo:** Metal/Latas, **Rojo:** Papel/Cartón).
- **Mecánicas implementadas:**
  - Pantalla inicial de historia y controles (`WBP_Intro`).
  - Recolección asistida por apuntado de cámara con la tecla **`E`** y almacenamiento en mochila oculta de 3 espacios (`Mochila (0/3)`).
  - Contenedores con letreros 3D flotantes tipo *billboard* que giran siempre hacia la cámara del jugador.
  - Generador automático de residuos (`BP_EcoSortSpawner`) y restauración visual del río (`BP_EcoSortRestauracion`).
  - Pantalla de victoria (`WBP_Victoria`) con transición directa al Nivel 2.

### Nivel 2: `Nivel2_CorrienteEnMovimiento`
- **Objetivo:** Clasificar **15 residuos** antes de que la salud del río llegue a **0%**.
- **Mecánicas nuevas de dificultad:**
  - **Corriente fluvial física (`AEcoSortCorriente`):** Volumen sobre el río que aplica flotación y arrastre continuo a los residuos que caen al agua.
  - **Drenaje progresivo de salud del río:** La barra de salud del río disminuye **`0.8%` por segundo** mientras la contaminación siga activa.
  - **Escenario por zonas:** Transición visual desde zona contaminada (tolvas, desagües, barriles tóxicos, rápidos, remolino) hasta zona en recuperación y zona restaurada (ahuehuetes, fauna, red de contención).
  - **Condición de derrota (`WBP_Derrota`):** Si el río alcanza `0%`, se despliega la pantalla de derrota con opción de reintentar el nivel.

---

## 3. Ingeniería de Prompts Aplicada al Desarrollo de Blueprints y Lógica (30%)

A continuación se documentan los prompts diseñados mediante **Ingeniería de Prompts** (estructurados en *Rol, Contexto, Tarea, Restricciones Técnicas y Formato de Salida*) utilizados con Inteligencia Artificial para construir los sistemas base en C++, Blueprints, UMG y scripts de Unreal Engine 5.8.

---

### Prompt 1 — Generación Procedural del Escenario en Python (Niveles 1 y 2)

> **Rol:** Actúa como un Technical Artist y Desarrollador de Herramientas en Unreal Engine 5 especializado en la API de Python (`unreal` module).  
> **Contexto:** Estoy desarrollando el videojuego educativo *EcoSort: San Juan del Río* en Unreal Engine 5.8. Necesito construir rápidamente los escenarios base de dos niveles: `Nivel1_OrillaGris` (parque deteriorado y río contaminado) y `Nivel2_CorrienteEnMovimiento` (transición en tres zonas: contaminada, en recuperación y restaurada con fauna y peligros fluviales).  
> **Tarea:** Genera scripts de Python ejecutables dentro del Editor de Unreal que construyan automáticamente el terreno, el cauce del río con material de agua animada mediante nodos de tiempo y ruido procedural, vegetación, mobiliario urbano, `PlayerStart` y carpetas organizadas en el *World Outliner*.  
> **Restricciones Técnicas:**  
> - Usar exclusivamente geometrías básicas de `/Engine/BasicShapes/` y materiales creados programáticamente con `MaterialEditingLibrary` en `/Game/EcoSort/Materiales/`.  
> - Todas las medidas deben definirse en metros y convertirse a centímetros (`x * 100.0`).  
> - Incluir una bandera `LIMPIAR_ESCENA` para poder re-ejecutar el script de forma idempotente.  
> **Salida esperada:** Scripts completos `ecosort_unreal_nivel1.py` y `ecosort_unreal_nivel2.py` listos para ejecutarse desde *Herramientas > Ejecutar script de Python*.

**Resultado obtenido:** Escenarios completos generados en segundos con materiales procedurales (`M_Agua_Sucia`, `M_Suelo_Seco`, `M_Lodo`) y jerarquía ordenada (`EcoSort_N1`, `EcoSort_N2`). Posteriormente se añadieron `limpiar_nivel1.py` y `limpiar_nivel2.py` para depurar props estáticos al sustituirlos por Blueprints interactuables.

---

### Prompt 2 — Sistema de Interacción, Apuntado Asistido e Inventario en Mochila (`BP_Itzel` y `BP_Residuo_*`)

> **Rol:** Actúa como un Programador Senior de Gameplay en Unreal Engine 5 (C++ y Blueprints).  
> **Contexto:** El personaje principal (`BP_Itzel`, heredado de `BP_ThirdPersonCharacter`) debe recoger residuos reciclables (`AEcoSortResiduo`: PET, Lata, Papel) y depositarlos en contenedores. Al usar mallas 3D realistas descargadas de Fab, acoplar el objeto al pecho provoca que la malla atraviese al personaje.  
> **Tarea:** Diseña e implementa en C++ la clase `AEcoSortResiduo` y el componente `UEcoSortInteractionComponent` que permita:  
> 1. Detectar residuos mediante un *SphereTrace* desde la cámara hacia la mira central con respaldo por proximidad y ángulo frontal.  
> 2. Almacenar hasta 3 residuos en un inventario tipo mochila ocultando la malla 3D al recoger (`SetActorHiddenInGame(true)`) y restaurándola si se suelta o rechaza.  
> 3. Al interactuar con un contenedor (`AEcoSortBote`), depositar automáticamente el primer residuo del inventario compatible con dicho contenedor.  
> **Restricciones Técnicas:**  
> - Exponer funciones y propiedades con `UFUNCTION(BlueprintCallable)` / `UPROPERTY(EditAnywhere, BlueprintReadWrite)` en español para configurar los Blueprints hijos sin tocar código.  
> - Emitir un delegado dinámico multicast (`OnInventarioCambiado`) cada vez que cambie la mochila para evitar consultas en `Event Tick`.  
> **Salida esperada:** Archivos `EcoSortTipos.h`, `EcoSortResiduo.h/.cpp`, `EcoSortInteractionComponent.h/.cpp` y receta paso a paso para configurar `BP_Itzel` y `BP_Residuo_*`.

**Resultado obtenido:** Sistema completo de inventario de 3 ranuras sin atravesamiento visual, apuntado preciso en tercera persona a 1500 cm y Blueprints configurados (`BP_Itzel` con malla `SKM_army_girl` y `ThirdPerson_AnimBP`, `BP_Residuo_PET`, `BP_Residuo_Lata`, `BP_Residuo_Papel`).

---

### Prompt 3 — Contenedores Inteligentes con Letreros 3D y GameState Reactivo (`BP_Bote_*`)

> **Rol:** Actúa como un Arquitecto de Sistemas de Juego en Unreal Engine 5.  
> **Contexto:** Necesito contenedores de reciclaje diferenciados por color (Azul para PET, Amarillo para Metal, Rojo para Papel) que validen si el residuo depositado es correcto y actualicen la puntuación y salud ambiental de forma desacoplada.  
> **Tarea:** Implementa en C++ `AEcoSortBote` y `AEcoSortGameState`:  
> 1. `AEcoSortBote` debe incluir un `UBoxComponent` trigger (`ZonaDeposito`), un arreglo `TiposAceptados` configurable en Blueprints hijos y un `UTextRenderComponent` flotante encima del bote.  
> 2. El letrero flotante debe actualizarse desde `OnConstruction` y orientarse hacia la cámara del jugador (*billboard*) sin deformarse si el Blueprint hijo cambia su escala.  
> 3. `AEcoSortGameState` debe sumar `+10` puntos y subir el porcentaje de hábitat por acierto, o restar `-5` puntos y devolver el residuo al suelo por error, notificando mediante delegados multicast.  
> **Restricciones Técnicas:**  
> - Usar `SetUsingAbsoluteScale(true)` en el texto flotante para evitar distorsión.  
> - No acoplar dependencias circulares hacia Widgets UMG desde `AEcoSortBote` o `AEcoSortGameState`.  
> **Salida esperada:** Clases `EcoSortBote.h/.cpp`, `EcoSortGameState.h/.cpp` y receta `docs/blueprints/BP_Bote.md` para crear `BP_Bote_Base` y sus 3 variantes con el modelo `trashbin` de Fab.

**Resultado obtenido:** Contenedores funcionales con letreros flotantes legibles desde cualquier ángulo (`PLÁSTICO (PET)`, `METAL (LATAS)`, `PAPEL / CARTÓN`) y retroalimentación inmediata de puntos y hábitat.

---

### Prompt 4 — Flujo de Niveles, GameMode Configurable y UI Reactiva (`WBP_Intro`, `WBP_HUD`, `WBP_Victoria`, `WBP_Derrota`)

> **Rol:** Actúa como un Especialista en UI/UX con Unreal Motion Graphics (UMG) y Game Framework de UE5.  
> **Contexto:** El juego consta de 2 niveles con metas y dificultades distintas (`Nivel1_OrillaGris` y `Nivel2_CorrienteEnMovimiento`). Necesito controlar inicio, progreso, victoria, derrota y transición entre niveles sin pérdida de foco de teclado/ratón.  
> **Tarea:** Implementa `AEcoSortGameMode` y la clase base `UEcoSortHUDBase`:  
> 1. `AEcoSortGameMode` debe permitir configurar cada nivel vía `FEcoNivelConfig` (meta de residuos, salud inicial del río, drenaje por segundo, intervalo de spawn y siguiente nivel) tanto desde `DataTable` como directamente en `BP_GameMode_Nivel2`.  
> 2. Al ganar o perder, debe desplegar `VictoriaWidgetClass` o `DerrotaWidgetClass`, activar el cursor y bloquear entrada en modo UI; y al iniciar cualquier nivel en `BeginPlay()`, restaurar `FInputModeGameOnly()` y ocultar el cursor para que el personaje responda tras cambiar de mapa.  
> 3. `UEcoSortHUDBase` debe suscribirse en `NativeConstruct()` a `AEcoSortGameState` y `UEcoSortInteractionComponent`, exponiendo `BlueprintImplementableEvent` para actualizar barras, puntos, meta e inventario.  
> **Restricciones Técnicas:**  
> - Prohibido usar `Event Tick` en widgets para refrescar valores numéricos.  
> - Limpiar dinámicamente los delegados en `NativeDestruct()`.  
> **Salida esperada:** `EcoSortGameMode.h/.cpp`, `EcoSortHUDBase.h/.cpp` y recetas detalladas en español para `WBP_Intro`, `WBP_HUD`, `WBP_Victoria` y `WBP_Derrota`.

**Resultado obtenido:** Interfaz limpia sin uso de *Tick*, transición fluida Nivel 1 $\rightarrow$ Nivel 2 con recuperación automática de controles y flujo completo de Intro, Victoria y Derrota.

---

### Prompt 5 — Mecánicas Ambientales Dinámicas: Spawner, Restauración y Corriente Física

> **Rol:** Actúa como un Ingeniero de Simulación Física y Ambiental en Unreal Engine 5.  
> **Contexto:** Para que los niveles sean rejugables y dinámicos, se requiere generación automática de residuos con límite de escena, transformación visual del agua del río conforme avanza la limpieza y física de arrastre fluvial en el Nivel 2.  
> **Tarea:** Desarrolla tres actores modulares heredables en Blueprint:  
> 1. `AEcoSortSpawner`: Temporizador sincronizado con el `GameMode` que valida `MaxResiduosEnEscena`, realiza trazado de línea al suelo dentro de un radio configurable e instancia aleatoriamente `BP_Residuo_PET`, `BP_Residuo_Lata` o `BP_Residuo_Papel`.  
> 2. `AEcoSortRestauracion`: Crea un `UMaterialInstanceDynamic` sobre el plano de agua del río para interpolar el color entre agua contaminada y limpia según el porcentaje de hábitat, y activa grupos de flora/fauna en hitos del `30%`, `60%` y `100%`.  
> 3. `AEcoSortCorriente`: Volumen `UBoxComponent` con `UArrowComponent` que en cada frame aplica interpolación de velocidad lineal y flotación suave a los residuos físicos dentro del río.  
> **Restricciones Técnicas:**  
> - Ignorar en `AEcoSortCorriente` cualquier residuo que ya esté siendo cargado (`EstaCargado() == true`).  
> - Usar `GetWorldTimerManager()` en el Spawner en lugar de `Tick`.  
> **Salida esperada:** Clases `EcoSortSpawner.h/.cpp`, `EcoSortRestauracion.h/.cpp`, `EcoSortCorriente.h/.cpp` y guías de configuración en el editor.

**Resultado obtenido:** Generación continua controlada, río reactivo al progreso del jugador y corriente de agua realista en el Nivel 2.

---

## 4. Reutilización de Bibliotecas Existentes y Assets Integrados

Para elevar la calidad visual optimizando tiempos de producción y memoria de video (VRAM), se integraron recursos existentes de **Fab / Quixel Megascans** dentro de los Blueprints del proyecto:

| Elemento del Juego | Blueprint / Clase Padre | Recurso / Biblioteca Integrada | Ajustes Realizados |
| :--- | :--- | :--- | :--- |
| **Personaje Jugable (Itzel)** | `BP_Itzel` (`BP_ThirdPersonCharacter`) | `civilian_girl` (`SKM_army_girl` + `ThirdPerson_AnimBP` de Fab) | Escalado a `0.78`, ajuste de altura `Z = -75.0` y conexión de `TryInteract` |
| **Botella PET** | `BP_Residuo_PET` (`AEcoSortResiduo`) | `water_bottles` (Fab) | Escalado a `1.5`, verificación de primitiva de colisión física |
| **Lata Metálica** | `BP_Residuo_Lata` (`AEcoSortResiduo`) | `SM_xmpkcf2_tier_3` (Quixel Megascans 1K) | Escalado a `2.0`, textura optimizada 1K |
| **Papel / Cartón** | `BP_Residuo_Papel` (`AEcoSortResiduo`) | `SM_yfkmajq_tier_3` (Quixel Megascans 1K) | Escalado a `1.5`, textura optimizada 1K |
| **Contenedores (3 colores)** | `BP_Bote_Azul`, `Amarillo`, `Rojo` (`AEcoSortBote`) | `trashbin` (Fab) | Materiales diferenciados + `TextoFlotante` 3D |

---

## 5. Compilación y Empaquetamiento (20%)

### A. Compilación C++ Verificada
Todas las clases del módulo `EcoSort` (`EcoSortEditor Win64 Development`) fueron compiladas mediante `UnrealBuildTool` (`Build.bat`) con **0 errores y 0 advertencias bloqueantes**, generando correctamente `UnrealEditor-EcoSort.dll` y `UnrealEditor-EcoSort.lib`.

### B. Optimización Previa al Empaquetamiento
- En `Config/DefaultEngine.ini` se desactivó el Ray Tracing por hardware (`r.RayTracing=False`) para evitar desbordamiento de memoria de video (VRAM) en equipos de gama media/escolar manteniendo iluminación Lumen.
- Se configuraron `EditorStartupMap` y `GameDefaultMap` apuntando a `/Game/Nivel1_OrillaGris.Nivel1_OrillaGris`.

### C. Pasos para Generar el Ejecutable Final (`.exe` para Windows)
1. En Unreal Editor, abrir **Editar > Ajustes del proyecto > Empaquetamiento** (*Packaging*):
   - **Build Configuration:** `Development` o `Shipping`.
   - **List of maps to include in a packaged build:** agregar `Nivel1_OrillaGris` y `Nivel2_CorrienteEnMovimiento`.
2. Ir al menú superior **Plataformas > Windows > Empaquetar proyecto** (*Package Project*).
3. Seleccionar una carpeta de salida limpia (ej. `D:\Builds\EcoSort_Windows\`).
4. Al finalizar (`BUILD SUCCESSFUL`), verificar que dentro de la carpeta generada se encuentre **`EcoSort.exe`** y probar ambos niveles desde el ejecutable independiente.

---

## 6. Evidencias de Avances en Clase (20%)

> *Espacio para adjuntar las capturas de pantalla finales antes de subir a Classroom:*
> 1. **Captura 1:** Vista del editor con `BP_Itzel`, `BP_Bote_*` con letreros flotantes y `WBP_HUD` en `Nivel1_OrillaGris`.
> 2. **Captura 2:** Pantalla de `WBP_Intro` y `WBP_Victoria` funcionando en tiempo de ejecución.
> 3. **Captura 3:** `Nivel2_CorrienteEnMovimiento` mostrando la corriente del río (`BP_EcoSortCorriente`), barra de drenaje y `WBP_Derrota`.
> 4. **Captura 4:** Compilación exitosa y carpeta con el ejecutable `EcoSort.exe` empaquetado.
