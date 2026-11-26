# Agenda de Contatos em C

Agenda de contatos de console, escrita em C, feita como trabalho final da disciplina **Fundamentos de Programação**. Ela inclui, lista, consulta e exclui contatos, e grava tudo em arquivo para os contatos continuarem lá quando o programa for aberto de novo.

```
           AGENDA DE CONTATOS
+--------------------------------------+
|  1 - Incluir contato                 |
|  2 - Listar contatos                 |
|  3 - Consultar contato pelo nome     |
|  4 - Excluir contato                 |
|  5 - Sair                            |
+------------   3 de 100 contatos -----+
Opcao:
```

## Funcionalidades

- **Incluir** um contato com nome completo (pode ter espaços) e telefone.
- **Listar** todos os contatos na ordem em que foram incluídos.
- **Consultar** pelo nome: mostra **todos** os contatos com aquele nome, não só o primeiro.
- **Excluir** pelo nome: os contatos seguintes andam uma posição para trás, sem deixar buraco.
- **Capacidade de 100 contatos.** Com a agenda cheia, aparece `Agenda cheia` e nada é incluído.
- Nome inexistente na consulta ou na exclusão mostra `Contato nao encontrado`.
- Agenda vazia e opção inválida são tratadas sem travar o programa.

### Extras

| Recurso | Como foi feito |
|---|---|
| Gravação em arquivo | Os contatos são lidos de `contatos.txt` quando o programa abre e gravados de novo depois de cada inclusão ou exclusão. Na primeira execução o arquivo ainda não existe, e o programa começa com a agenda vazia. |
| `typedef struct` | Cada contato é um `Contato` com `nome` e `telefone`. A agenda é um vetor `Contato agenda[MAX]`. |
| Visual no terminal | Limpa a tela, barra de título colorida, menu com moldura, barra de status e mensagens coloridas, tudo com sequências de escape ANSI, sem bibliotecas específicas de sistema. |

## Como compilar e executar

### Dev-C++ (Windows)

1. Abra o `agenda.c` (ou o projeto `.dev`).
2. Tecle **F11** (compilar e executar).

### Linux / macOS / MinGW

```bash
gcc -std=c99 -Wall -Wextra -o agenda agenda.c
./agenda
```

O arquivo `contatos.txt` é criado na pasta de onde o programa é executado.

## Estrutura do código

Tudo fica em [`agenda.c`](agenda.c). O `main` só tem o laço do menu e o `switch`. Cada operação é uma função:

| Função | Recebe | Devolve | O que faz |
|---|---|---|---|
| `limparTela` | nada | nada | Apaga a tela e leva o cursor para o canto (`\033[2J\033[H`). |
| `titulo` | nada | nada | Mostra a barra de título azul. |
| `menu` | `total` | nada | Mostra o menu com moldura e a quantidade de contatos. |
| `carregar` | vetor `agenda` | quantidade lida | Lê `contatos.txt`. Se ele não existe, devolve 0. |
| `gravar` | `agenda`, `total` | nada | Recria `contatos.txt` com todos os contatos. |
| `incluir` | `agenda`, `total` | nova quantidade | Testa `Agenda cheia` antes de ler e põe o contato na posição `total`. |
| `listar` | `agenda`, `total` | nada | Mostra os contatos ou avisa que a agenda está vazia. |
| `consultar` | `agenda`, `total` | nada | Compara cada nome com `strcmp` e conta quantos achou. |
| `excluir` | `agenda`, `total` | nova quantidade | Acha a posição e traz os seguintes para trás (`agenda[i] = agenda[i + 1]`). |

O vetor é passado por parâmetro e alterado direto na função. A quantidade é uma variável comum, por isso volta para o `main` pelo `return`.

### Formato do arquivo

Cada contato ocupa duas linhas, o nome e depois o telefone:

```
Ana Paula Souza
47 99999-0000
Joao da Silva
47 98888-1111
```

## Portabilidade

- Só C padrão (`stdio.h` e `string.h`). Não usa `conio.h`, `windows.h`, `system("cls")` nem `fflush(stdin)`.
- As cores e a limpeza de tela usam sequências ANSI. Elas funcionam em terminais Linux e macOS e no Windows 10/11 (Windows Terminal). Num console antigo do Windows aparecem símbolos soltos como `←[36m`, mas o programa continua funcionando.
- As mensagens não têm acento, para aparecerem certas no console do Windows.

## Equipe

- Integrante 1
- Integrante 2
- Integrante 3

## Créditos

Trabalho baseado no enunciado "Agenda de Contatos" da disciplina Fundamentos de Programação, prof. Manfred Heil Junior ([Escalada.dev](https://escalada.dev/modelos/fundamentos-de-programacao/agenda-de-contatos/)).
