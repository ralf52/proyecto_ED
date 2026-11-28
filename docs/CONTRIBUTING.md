# Guía de Contribución

Repositorio privado para uso exclusivo de la cátedra. Por favor, seguí estas instrucciones al pie de la letra para evitar problemas de compatibilidad entre sistemas.

---

## Requisitos previos

Antes de empezar, asegurate de tener instalado:

- [Git](https://git-scm.com/install/windows) — control de versiones
- [Visual Studio Code](https://code.visualstudio.com/download?_exp_download=d53503e735) — editor recomendado

>    **Tip:** Instalá todo antes de continuar. VSCode se usará como editor por defecto de Git y como cliente gráfico.

---

## Configuración de Git

### 1. Verificar la instalación

Abrí una terminal dentro de VSCode (`Ctrl + ñ` o `Terminal > Nueva terminal`) y ejecutá:

```cmd
git --version
```

Si devuelve un número de versión (ej. `git version 2.43.0`), Git está correctamente instalado.

### 2. Configurar datos personales

>    **Importante:** Copiá y pegá **un comando a la vez** para detectar errores en el momento.
>
> puedes consultar tu configuración actual en cualquier momento con:
> - `git config --global --list`   configuración global (todo el sistema)
> - `git config --local --list`   configuración del repositorio actual

```cmd
# ------------------- Configuración mínima -------------------
# Nombre de usuario (aparecerá en los commits)
git config --global user.name "<nombre>"

# Correo asociado a tu cuenta
git config --global user.email "<correo>"

# Editor por defecto: VSCode | evita bugs al editar mensajes de commit
git config --global core.editor "code --wait"

# Colores en la terminal para mejor legibilidad
git config --global color.ui true

# Manejo de saltos de línea: descarga CRLF (Windows) y sube LF (GitHub/Linux/Mac)
git config --global autocrlf true
```

### 3. Ejemplo completo

```cmd
git config --global user.name "leo"
git config --global user.email "leo@gmail.com"
git config --global core.editor "code --wait"
git config --global color.ui true
git config --global autocrlf true
```

Verificá que todo quedó bien configurado:

```cmd
git config --global --list
```

---

## Clonar el repositorio

### 1. Posicionate en la carpeta de descargas

Abrí la terminal de VSCode y movete a tu carpeta de descargas (ahí vamos a clonar el repo temporalmente):

```cmd
cd %USERPROFILE%\Downloads
```

Si preferies clonar en otra ruta (por ejemplo, dentro de `Documents`), usá `cd` hasta la carpeta que quieras.

### 2. Clonar el repositorio

```cmd
git clone https://github.com/AntonioRo6253/arquitectura_de_computadoras_udg.git
```

Al ejecutarlo:

- Si es la **primera vez** que usás Git con GitHub, va a abrirse una ventana del navegador pidiéndote iniciar sesión. **Iniciá sesión con la cuenta autorizada** y aceptá los permisos.
- Si ya estás logueado con la cuenta correcta, la descarga arranca automáticamente.
- Si te sale un error **404 / Repository not found**, casi siempre es porque estás logueado con la cuenta equivocada. Cerrá sesión en GitHub y vuelve a entrar con la correcta.

### 3. Entrar a la carpeta del repo

```cmd
cd proyecto_ED
```

Ya estás dentro del repositorio. puedes abrirlo en VSCode con:

```cmd
code .
```

### 4. Moverlo (opcional)

Si clonaste en `Downloads` y querés tenerlo en otra ubicación definitiva, puedes **arrastrar la carpeta** a donde quieras (Escritorio, Documentos, etc.). No hace falta volver a clonar — Git sigue funcionando siempre que no muevas archivos *dentro* del repo.

---

## Cómo contribuir

### Estructura de carpetas

Todo el codigo debe estar **dentro de la carpeta**:

```
pryecto_ED/
```

Si creas nuevos headers o nuevos sources tienes que agregar el nombre de estos archivos .h o .cpp dentro de **.vscode/task.json**

### Flujo de trabajo recomendado

Si no haz usado Git en VSCode, mirá este fragmento del tutorial (empieza en el minuto **7:40**):

   [Tutorial: usar Git desde VSCode](https://youtu.be/lGfuztkRr4k?t=460)

La pestaña **Source Control** de VSCode (icono de ramas en la barra lateral izquierda) permite hacer `commit`, `push` y `pull` sin escribir comandos.

![Barra de control de código fuente de VSCode](https://github.com/AntonioRo6253/arquitectura_de_computadoras_udg/blob/main/docs/sources/Vscode_barra_git.png)

### Pasos básicos

1. **Actualizá tu copia local** antes de empezar a trabajar:
   ```cmd
   git pull
   ```
2. **Creá tu proyecto** dentro de `arquitectura de computadoras/`.
3. **Revisá los cambios** en la pestaña Source Control de VSCode.
4. **Stage** los archivos que quieras subir (evitá subir carpetas temporales como `.Xil/`, `*.jou`, `*.log`).
5. **Commit** con un mensaje descriptivo:
   ```
   feat: agregar contador BCD de 4 bits
   ```
6. **Push** al repositorio remoto.

### Convención de mensajes de commit (recomendado)

| Prefijo    | Uso                                      |
|------------|------------------------------------------|
| `feat:`    | Nueva funcionalidad o proyecto           |
| `fix:`     | Corrección de un error                   |
| `docs:`    | Cambios en documentación                 |
| `refactor:`| Reorganización sin cambios funcionales   |
| `test:`    | Agregado o modificación de testbenches   |

---

## Problemas comunes

| Problema | Solución |
|----------|----------|
| `git: command not found` | Reinstalar Git y reiniciar VSCode |
| VSCode abre pero no espera al commit | Verificar `git config --global core.editor "code --wait"` |
| `Repository not found` al clonar | Estás logueado con una cuenta sin acceso. Cerrá sesión en GitHub y entrá con la **cuenta autorizada** |
| Archivos `.Xil` o `*.log` en el commit | Agregarlos al `.gitignore` del proyecto |
| Conflictos al hacer `pull` | Avisar al grupo antes de forzar cambios (`push --force` **no** se usa en este repo) |

---

## Sugerencias del repositorio

-   **No** hacer `push --force` — puedes borrar el trabajo de tus compañeros.
-   **No** subir carpetas de build o temporales de Vivado (`.Xil/`, `*.jou`, `*.log`, `*.str`).
-   **No** usar una cuenta de GitHub distinta a la autorizada (el repo es privado, no vas a poder acceder).
-   Hacer `pull` antes de empezar a trabajar.
-   Usar mensajes de commit claros y en imperativo.
-   Consultar al grupo ante cualquier duda antes de romper algo.

---