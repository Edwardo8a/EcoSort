# Receta de Blueprint: WBP_Derrota (Pantalla de Derrota)

**Proyecto:** EcoSort: San Juan del Río  
**Rol del Widget:** Pantalla que aparece en Nivel 2 cuando la salud del río llega al 0%  
**Clase Padre:** `User Widget`  
**Ubicación recomendada:** `/Game/EcoSort/UI/WBP_Derrota`

---

## 1. Creación del Widget Blueprint
1. En el **Almacén de contenido**, ve a `/Game/EcoSort/UI/`.
2. Clic derecho > **Interfaz de usuario** > **Blueprint de widget** (*User Widget*).
3. Nómbralo **`WBP_Derrota`** y ábrelo.

---

## 2. Diseño Visual (Pestaña Diseñador)
1. Arrastra un **Panel de lienzo** (*Canvas Panel*).
2. Adentro coloca:
   * **Image** (`Fondo_RojoOscuro`): Anclas en pantalla completa (4 esquinas), Offsets en `0`, color rojo muy oscuro (`R:0.15, G:0, B:0, A:0.85`).
   * **Text** (`Texto_Titulo`): **`¡EL RÍO SE CONTAMINÓ!`** (Tamaño `46`, color rojo claro / blanco, centrado arriba).
   * **Text** (`Texto_Subtitulo`): **`La corriente arrastró demasiados residuos. ¡Inténtalo de nuevo!`** (Tamaño `20`, color blanco, centrado).
   * **Button** (`Boton_Reintentar`): Centrado abajo, color rojo/naranja.
     - Adentro pon un **Text** que diga: **`REINTENTAR NIVEL`**.

---

## 3. Lógica del Botón (Pestaña Grafo)
1. Selecciona **`Boton_Reintentar`** en **Variables** (izquierda) $\rightarrow$ clic derecho $\rightarrow$ **Añadir evento > On Clicked**.
2. Desde el pin blanco de salida de `On Clicked`:
   - Busca **`Open Level (by Name)`**.
   - En **Level Name** escribe exactamente: **`Nivel2_CorrienteEnMovimiento`**.
3. **Compila y Guarda**.
