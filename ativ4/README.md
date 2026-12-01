Problema escolhido:

> Série de potência de Euler para precisão arbitrária. 

Bibliotecas utilizadas:
- mpich (MPI) para paralelismo.
- GMP (GNU Multiple Precision Arithmetic Library) para números com precisão arbitrária. 


Pré-requisitos para compilar:
```bash
sudo apt install mpich libopenmpi-dev openmpi-bin
```

Para testar é só rodar o seguinte comando, vai fazer teste para 1, 2 e 4 threads.
```bash
make run
```


