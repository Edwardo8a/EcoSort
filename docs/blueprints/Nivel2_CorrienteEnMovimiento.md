# Receta de Nivel 2: Corriente en Movimiento

**Proyecto:** EcoSort: San Juan del Río  
**Mapa:** `/Game/Nivel2_CorrienteEnMovimiento`  

---

## 1. Crear el Blueprint de Corriente (`BP_EcoSortCorriente`)
1. En `/Game/EcoSort/Blueprints/` (o `/Game/EcoSort/`), clic derecho > **Clase de Blueprint**.
2. Busca y selecciona **`EcoSortCorriente`**.
3. Nómbralo **`BP_EcoSortCorriente`**.
4. Ábrelo y en **Detalles > Eco Sort > Corriente**:
   - **Velocidad Corriente:** `140.0` (cm/s).
   - **Fuerza Flotacion:** `25.0`.
5. **Compila y Guarda**.

### Colocar en el Mapa `Nivel2_CorrienteEnMovimiento`:
1. Arrastra **`BP_EcoSortCorriente`** sobre el agua del río (`Rio_Agua_Rio`).
2. Rota la flecha azul/blanca (`FlechaDireccion`) para que apunte en la dirección en que corre el agua.
3. Ajusta el tamaño de **`ZonaCorriente`** en Detalles (**Box Extent**) si necesitas cubrir un tramo más largo o ancho del río.

---

## 2. Configurar el GameMode para Nivel 2 (`BP_GameMode_Nivel2`)
1. En el Almacén de contenido, busca **`BP_ThirdPersonGameMode`**.
2. Clic derecho > **Duplicar** $\rightarrow$ nómbralo **`BP_GameMode_Nivel2`**.
3. Ábrelo y en **Detalles** ajusta:
   - **Eco Sort > Configuracion > Config Nivel Actual**:
     - **Nombre Nivel:** `Nivel 2 - Corriente en Movimiento`
     - **Meta Residuos:** `15`
     - **Nivel Rio Inicial:** `100.0`
     - **Drenaje Rio Por Segundo:** `1.0` *(baja 1% por segundo mientras no completes la meta)*
     - **Intervalo Spawn:** `3.0` *(salen residuos más rápido)*
     - **Max Residuos En Escena:** `8`
   - **Eco Sort > UI**:
     - **Victoria Widget Class:** `WBP_Victoria`
     - **Derrota Widget Class:** `WBP_Derrota`
4. **Compila y Guarda**.
5. En el mapa `Nivel2_CorrienteEnMovimiento`, abre **Configuración del mundo** (*World Settings*) $\rightarrow$ **GameMode Override** = **`BP_GameMode_Nivel2`**.

---

## 3. Conectar "Siguiente Nivel" en `WBP_Victoria`
1. Abre **`WBP_Victoria`**, en el **Diseñador** agrega un segundo botón arriba de Reiniciar con el texto **`SIGUIENTE NIVEL`** (nómbralo **`Boton_Siguiente`**).
2. En el **Grafo**, en `On Clicked (Boton_Siguiente)`:
   - Llama a **`Get Game Mode`** $\rightarrow$ **`Cast to EcoSortGameMode`** $\rightarrow$ **`Cargar Siguiente Nivel`**.
   *(En Nivel 1, `Siguiente Nivel` ya apunta automáticamente a `Nivel2_CorrienteEnMovimiento`)*.
