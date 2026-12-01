# Enunciado

O trabalho é constituído pela implementação de uma aplicação paralela utilizando MPI, usando linguagem Python ou C.

A implementação deve ter uma versão serial e uma paralela, para comparação de desempenho, e a paralelização precisa ser relevante (ou seja, não basta abrir trabalhos paralelos que não contribuam ou paralelizar um problema que não tenha sentido).

- Pode ser implementada uma solução descrita em artigo científico ou livro, desde que você construa o algoritmo;

- Não pode ser entregue qualquer solução usada como exemplo em sala;

- Não pode ser entregue algoritmo de teste de senha por dicionário, similar aos trabalhos anteriores da disciplina e que foi o exemplo de sala;

Quando decidir o modelo que seguirá, me avise para que a ideia seja avaliada e sugestões e/ou dicas sejam passadas.

Caso não consiga pensar em um algoritmo, fale comigo. Tenho algumas sugestões e exemplos que podem auxiliá-los a escolher uma direção.

Entregar o código-fonte da solução e uma explicação do problema analisado.

Trabalho individual ou em dupla.

Valor: peso 3 nas atividades práticas (do total de 10 pesos, valendo 90% da nota final).

---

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


