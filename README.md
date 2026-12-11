<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:203a43,100:2c5364&height=180&section=header&text=pipex&fontSize=60&fontColor=ffffff&animation=fadeIn&fontAlignY=38" width="100%" alt="pipex" />

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&size=20&duration=2500&pause=700&color=2F81F7&center=true&vCenter=true&width=500&lines=Las+tuber%C3%ADas+de+la+shell%2C+en+C;Procesos%2C+pipes+y+redirecciones;42+Madrid+%7C+C" alt="Las tuberías de la shell, en C" />

</div>

## 📖 Descripción

Programa en **C** que reproduce el comportamiento de las tuberías de la shell, usando procesos, `pipe` y redirección de descriptores.

```bash
./pipex infile "cmd1" "cmd2" outfile
```

Equivale a:

```bash
< infile cmd1 | cmd2 > outfile
```

## 🧠 Funcionamiento

1. Abre los archivos de entrada y salida.
2. Crea la tubería con `pipe`.
3. Lanza un proceso por comando con `fork`.
4. Redirige entrada y salida con `dup2`.
5. Busca cada ejecutable en `PATH` y lo lanza con `execve`.
6. Cierra los descriptores y espera a los hijos con `waitpid`.

## ⚙️ Compilación

```bash
make          # parte obligatoria
make bonus    # con bonus
make clean    # borra los objetos
make fclean   # borra objetos y ejecutables
make re       # recompila desde cero
```

## 🚀 Uso

```bash
./pipex infile "grep hola" "wc -l" outfile
./pipex infile "ls -l" "head -n 3" outfile
```

## ⭐ Bonus

### Varias tuberías

```bash
./pipex infile "cmd1" "cmd2" "cmd3" ... "cmdn" outfile
```

Equivale a:

```bash
< infile cmd1 | cmd2 | cmd3 ... | cmdn > outfile
```

### `here_doc`

```bash
./pipex here_doc LIMITADOR "cmd1" "cmd2" outfile
```

Equivale a:

```bash
cmd1 << LIMITADOR | cmd2 >> outfile
```

## 🧪 Pruebas

Compara el resultado con el de la shell:

```bash
printf "hola\nadios\nhola\n" > infile

./pipex infile "grep hola" "wc -l" outfile
< infile grep hola | wc -l > esperado
diff outfile esperado && echo "OK"

valgrind --trace-children=yes --track-fds=yes --leak-check=full \
    ./pipex infile "grep hola" "wc -l" outfile
```

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:2c5364,50:203a43,100:0f2027&height=90&section=footer" width="100%" alt="" />
