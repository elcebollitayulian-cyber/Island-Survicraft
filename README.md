# 🏝️ Island Survicraft

**Island Survicraft** es un proyecto *homebrew* de supervivencia en primera persona en 3D, crafteo, exploración, construcción y gestión de recursos creado desde cero para consolas portátiles de Nintendo (**Nintendo DS**, **Nintendo 3DS** y **Game Boy Advance**).

El proyecto cuenta con gráficos propios, texturas propias, música propia, efectos de sonido propios, menús personalizados y mecánicas diseñadas específicamente para exprimir el hardware de cada consola.

---

## 📖 Sinopsis y Cómo Empezó Todo

> *"Estoy Perdido en una isla Desierta, Podría Construir una Casa, Buscar Cosas, Ropa, Comida, Bebida y agua, y Construir hasta una cama e internet Para una Señal. Me he Dado Cuenta que hay un cerro para la vista y he visto hace Rato unas 5 islas lejanas; una de las islas Parece un Campo Militar. Hay Muchos Recursos en estas islas, así que... ¡Manos a la Obra!"*

Todo comienza cuando despiertas varado en la orilla de **El Hogar**, una isla aparentemente desierta. Sin más herramientas que tu ingenio y una linterna, descubres que no estás solo en el archipiélago: a lo lejos se divisan otras islas llenas de recursos vitales, ciudades abandonadas, peligros biológicos, supervivientes y misterios por resolver. Tu objetivo es sobrevivir al paso del tiempo, gestionar tus necesidades básicas, fabricar armas, construir tu propio refugio con conexión a internet y explorar cada rincón de las islas.

---

## ⚙️ Información y Mecánicas Generales del Juego

* **Ciclo de Día y Noche en Tiempo Real:** Cada partida simula un ciclo completo de **24 horas en 24 minutos reales** (1 minuto real equivale a 1 hora dentro del juego), con cambios dinámicos de iluminación y ambiente.
* **Sistema de Supervivencia (Barras de 100 a 0):**
  * ❤️ **Vida:** Baja si alguna de tus necesidades llega a 0, por ataques de enemigos o caídas desde gran altura.
  * ⚡ **Energía:** Se consume al correr rápido y realizar esfuerzos físicos.
  * 🍖 **Comida:** Debes buscar o recolectar alimentos para evitar morir de hambre.
  * 💧 **Bebida:** Necesitas mantenerte hidratado constantemente.
* **Crafteo, Inventario y Construcción:** Desde tu mochila puedes acceder al icono de construcción para fabricar armas de defensa (como contra zombis), herramientas, ropa, camas, estructuras para tu casa e incluso equipos para tener **señal de internet** en tu refugio.
* **Linterna Infinita:** Un objeto esencial que nunca se agota y que **siempre conservas incluso después de morir** para no quedar nunca a oscuras durante la noche.
* **Sistema de Muerte y Reaparición:** Si tu vida llega a 0, aparece la pantalla *"HAS MUERTO"*. Tu mochila con todos tus objetos queda tirada en el lugar exacto donde moriste, mientras que tú reapareces en la orilla de la isla en la que te encontrabas.
* **Sistema Completo de 5 Menús:**
  1. **Pantalla de Título:** Logotipo propio de *Island Survicraft* con fuente tropical sobre vista al mar arriba, y *Press Start* con fuente de dibujo sobre fondo de madera abajo.
  2. **Menú Principal:** 5 ranuras de guardado y opciones de *Copiar* y *Borrar*.
  3. **Menú de Selección de Islas:** Lista de islas sobre fondo de agua con ventana de confirmación (*Sí / No*).
  4. **Menú de Nota Inicial:** Aparece al iniciar una partida vacía narrando el comienzo de la historia.
  5. **Menú de Muerte:** Pantalla con fondo de calavera y opciones de reaparición.

---

## 🎮 Las 3 Versiones del Proyecto

Este repositorio alberga el desarrollo de las tres entregas oficiales del universo **Island Survicraft**, compiladas automáticamente mediante GitHub Actions:

---

### 1. 🟦 Island Survicraft (Versión Original - Nintendo DS)
La entrega original diseñada desde cero para aprovechar la doble pantalla, el motor 3D y el lápiz táctil de la Nintendo DS.

#### 🕹️ Controles (Nintendo DS):
* **Cruceta:** Moverse por el escenario.
* **Botón L:** Girar la cámara a la izquierda.
* **Botón R:** Girar la cámara a la derecha.
* **Botón A:** Saltar / Confirmar opciones.
* **Botón B:** Correr más rápido (consume energía) / Cancelar / Volver atrás.
* **Botón X:** Encender y apagar la linterna de tiempo infinito.
* **Botón Y:** Abrir puertas (con transición de carga) y recoger objetos o recursos.
* **Botón START:** Abrir el menú de pausa (*Guardar partida, Salir al menú principal, Continuar*).
* **Botón SELECT:** Abrir el menú de selección de islas (al elegir una, aparece el aviso *"¿Quieres ir a la isla?"* con `A` para Sí y `B` para No).
* **Pantalla Táctil (Lápiz Táctil):** Uso exclusivo para abrir y gestionar la mochila/inventario, usar el icono de construcción, interactuar con menús y visualizar las barras de Vida, Energía, Comida y Bebida sobre fondo de madera.

#### 🏝️ Las 6 Islas Originales:
1. **El Hogar:** Tu punto de partida en la orilla. Clima soleado, cuenta con una cascada, un banco de trabajo, montañas y un cerro con escaleras rocosas para observar el horizonte.
2. **City Island:** Una ciudad abandonada repleta de recursos para saquear. Clima soleado con niebla ligera.
3. **Zombieland:** Clima con niebla ligera y ambiente contaminado. Es la única isla habitada por **zombis controlados por IA**. Cuenta con un campo militar, recursos valiosos y una torre anti-soldados/anti-zombis en la orilla con auriculares para vigilar el campo.
4. **Barriland:** La única isla habitada por supervivientes pacíficos. Es un barrio compuesto por 5 cuadras, 5 esquinas y 5 calles bajo un clima soleado.
5. **Himaland:** Una isla montañosa con clima ligeramente nevado, inspirada en la cordillera del Himalaya.
6. **Mall:** Un enorme centro comercial abandonado en una isla bajo un clima nublado (sin lluvia, sin peligros y sin personas). Contiene tiendas de ropa, comida, bebida y escaleras normales (sin escaleras mecánicas/metálicas). Puedes encender las luces y bombillos de cada rincón mediante interruptores (duran infinitamente) y cruzar puertas con `Y` para cargar distintas secciones.

---

### 2. 🟥 Island Survicraft: Nintendo 3DS Edition (Versión Mejorada)
Siguiendo la filosofía de las ediciones mejoradas (*tipo Nintendo Switch 2 Edition*), esta edición expande y potencia el juego original aprovechando toda la capacidad técnica de la Nintendo 3DS.

#### ✨ Novedades Técnicas y Mejoras:
* **Gráficos y Resolución:** Mejoras visuales, texturas de mayor detalle y resolución nativa de Nintendo 3DS.
* **Pantalla Completa y Fluidez:** Modo en pantalla completa acompañado de muchas más animaciones y transiciones entre acciones y escenarios.
* **Hardware Exclusivo:** Integración del **micrófono real de la consola** para mecánicas de sigilo y supervivencia.

#### 🕹️ Controles (Nintendo 3DS Edition):
* **Botón Deslizante (Circle Pad) / Cruceta:** Moverse libremente por el entorno.
* **Botón L / R (o Palanca C en New 3DS):** Girar la cámara a la izquierda y derecha.
* **Botón A:** Saltar / Confirmar opciones / Asegurar puertas o colocar silla en refugios.
* **Botón B:** Correr más rápido (consume energía) / Cancelar.
* **Botón X:** Encender y apagar la linterna infinita.
* **Botón Y:** Abrir puertas (con transición), interactuar con objetos y recoger recursos.
* **Botón START:** Menú de pausa (*Guardar partida, Salir al menú principal, Continuar*).
* **Botón SELECT:** Menú de viaje rápido entre las 11 islas.
* **Pantalla Táctil:** Gestión del inventario/mochila, menú de construcción y barras de estado.
* **Micrófono Integrado (3DS):** Se activa automáticamente en escondites específicos (como el baño de la torre en *La Carretera de la Muerte*); detecta ruido real y alerta a los enemigos si hablas o gritas.

#### 🏝️ 5 Islas Extra Exclusivas (11 Islas en total):
1. **Montañotas:** Montañas extremadamente altas bajo un clima soleado. Al subir a la cima, una densa capa de nubes cubre la vista hacia abajo. Cuenta con cuevas con recursos ocultos y puentes resistentes sin muros laterales (una caída desde la cima provoca la muerte instantánea).
2. **Estación Solar:** Una torre de miles de metros de altura que llega hasta las nubes. Arriba hay una estación con suelos y paredes agrietadas, recursos, un gran laberinto y un pasillo largo con una puerta-portal que lleva a una **isla volcánica** habitada por dinosaurios hostiles. *Peligro:* Entre las **22:00 y las 03:00** el volcán hace erupción y la lava inunda el suelo, obligándote a refugiarte dentro de cabañas resistentes a la lava.
3. **Isla de los Salvajes:** Una isla gigante con clima ligeramente nevado, una montaña central, cabañas, recursos avanzados y animales salvajes peligrosos.
4. **La Carretera de la Muerte:** Inspirada en las carreteras montañosas más peligrosas de Estados Unidos. Clima siempre nublado con lluvia, tormentas eléctricas y rayos (requiere refugiarse en cuevas). Tiene cuevas escondidas con los recursos más preciados, un bosque gigante y una torre de vigilancia en la cima.
   * *Terror y Supervivencia (IA y Micrófono):* El bosque está acechado por **Siren Head** controlado por IA, quien caza a los supervivientes que se pierden (puedes escuchar sus gritos desgarradores a lo lejos). A las **03:00 AM**, Siren Head sube a la torre de vigilancia y permanece hasta las **05:00 AM**; debes ponerle seguro a la puerta o bloquearla con una silla mientras te observa por la ventana. Además, puedes esconderte en el baño de la torre, donde se activará el **micrófono de la 3DS** (referencia a *Fears to Fathom: Ironbark Lookout*): debes guardar silencio absoluto en la vida real o te encontrará.
5. **City Island (Metrópoli Viva):** Una versión adicional y habitada de la ciudad con supervivientes, señal de internet activa y abundantes recursos.

---

### 3. 🟪 Island Survicraft for GBA (Adaptación para Game Boy Advance)
Una adaptación técnica del juego original de Nintendo DS diseñada desde cero para Game Boy Advance, conservando un **motor gráfico en 3D** real dentro del hardware de 32 bits.

#### 🔧 Detalles de la Adaptación:
• Motor 3D Reescrito desde Cero: Programado específicamente para renderizar entornos 3D en la CPU de la Game Boy Advance sin chip gráfico 3D dedicado.
• Adaptación Total a Una Sola Pantalla: Todo lo que en Nintendo DS se dividía en dos pantallas ha sido rediseñado y unificado para caber perfectamente en la única pantalla de la GBA:
	• Menú de Selección de Partidas: En la parte superior de la pantalla aparece el texto "Selecciona una Partida" junto a las 5 ranuras de guardado y las opciones de Copiar y Borrar integradas debajo.
	• Pantalla de Muerte: Muestra el aviso de "HAS MUERTO" y el mensaje de la mochila en la zona central, mientras que las 2 opciones (Reaparecer y Salir) están adaptadas en la parte inferior de la pantalla.
	• Interfaz de Juego (HUD): Las barras de Vida, Energía, Comida y Bebida, la mochila/inventario y el menú de construcción se integran de forma compacta en la pantalla única sin necesidad de panel táctil.
• Recorte de Islas Originales: Para ajustarse a la capacidad del hardware, se omiten tres islas de la versión de DS (Barriland, Himaland y Mall).

🕹️ Controles Adaptados (Game Boy Advance):

Debido a que la GBA no cuenta con botones X, Y ni pantalla táctil, todos los controles fueron reconfigurados para funcionar con los botones disponibles de la consola:
• Cruceta (Arriba / Abajo / Izquierda / Derecha): Moverse por el escenario y navegar por los menús y opciones.
• Botón L: Girar la cámara a la izquierda.
• Botón R: Girar la cámara a la derecha.
• Botón A: Saltar / Abrir puertas (con transición) / Recoger objetos y recursos / Confirmar opciones.
• Botón B: Correr más rápido (consume energía) / Cancelar / Volver atrás.
• Botón SELECT: Encender y apagar la linterna de tiempo infinito.
• Botón START: Abrir el menú unificado en pantalla única (acceso a Mochila/Inventario, Construcción, Selección de Islas, Guardar partida, Continuar y Salir al menú principal).

🏝️ 2 Islas Extra Exclusivas de GBA:

1. Festipark: Un parque con temática de festival donde puedes entrar a diversas atracciones y zonas para explorar y recolectar recursos avanzados adaptados a esta edición.
2. Isla de lo Más Alto: Una isla de mayor tamaño presidida por una montaña aún más alta que las de la versión original, llena de cuevas ocultas y escondidas con materiales especiales para la construcción
