# Receta de Blueprint: WBP_Intro (Pantalla de Bienvenida)

**Proyecto:** EcoSort: San Juan del Río  
**Rol del Widget:** Introducción con historia corta y controles antes de iniciar el Nivel 1  
**Clase Padre:** `User Widget`  
**Ubicación recomendada:** `/Game/EcoSort/UI/WBP_Intro`

---

## 1. Creación y Diseño (Pestaña Diseñador)
1. En `/Game/EcoSort/UI/`, clic derecho > **Interfaz de usuario** > **Blueprint de widget** (*User Widget*) > nómbralo **`WBP_Intro`**.
2. Arrastra un **Panel de lienzo** (*Canvas Panel*).
3. Adentro coloca:
   * **Image** (`Fondo`): Anclas en pantalla completa (4 esquinas), Offsets en `0`, color verde bosque oscuro / negro (`R: 0,03 | G: 0,08 | B: 0,05 | A: 0,9`).
   * **Text** (`Texto_Titulo`): **`ECOSORT: SAN JUAN DEL RÍO`** (Tamaño `48`, color verde claro / dorado, centrado arriba).
   * **Text** (`Texto_Historia`):  
     **`La orilla del río necesita tu ayuda. Recoge los residuos con [E] (hasta 3 en tu mochila) y clasifícalos en el bote correcto: Azul = PET | Amarillo = Metal | Rojo = Papel.`**  
     *(Tamaño `22`, color blanco, centrado en medio).*
   * **Button** (`Boton_Comenzar`): Centrado abajo, color verde brillante, con un **Text** adentro que diga **`COMENZAR MISIÓN`**.

---

## 2. Lógica del Botón (Pestaña Grafo)
1. En **Variables** (izquierda), clic derecho en **`Boton_Comenzar`** $\rightarrow$ **Añadir evento > On Clicked**.
2. Clic derecho en espacio vacío $\rightarrow$ busca **`Get Game Mode`**.
3. Del pin azul de `Get Game Mode` $\rightarrow$ **`Cast to EcoSortGameMode`**.
4. Conecta **`On Clicked`** $\rightarrow$ **`Cast to EcoSortGameMode`** $\rightarrow$ **`Cerrar Intro`** (*CerrarIntro*).
5. **Compila y Guarda**.

---

## 3. Activarla en Nivel 1
1. Abre **`BP_ThirdPersonGameMode`** (el de Nivel 1).
2. En **Detalles > Eco Sort > UI > Intro Widget Class**: selecciona **`WBP_Intro`**.
3. En **`BP_GameMode_Nivel2`**, déjalo en **`None`** para que al avanzar al Nivel 2 entres directo a jugar sin repetir la intro.
