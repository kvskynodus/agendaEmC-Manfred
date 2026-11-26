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

## Sumário

1. [Como compilar e executar](#1-como-compilar-e-executar)
2. [Requisitos do enunciado e onde cada um está no código](#2-requisitos-do-enunciado-e-onde-cada-um-está-no-código)
3. [Padrão de código exigido](#3-padrão-de-código-exigido)
4. [Explicação do código, função por função](#4-explicação-do-código-função-por-função)
5. [Bônus implementados](#5-bônus-implementados)
6. [Nota esperada](#6-nota-esperada)
7. [Checklist de conferência](#7-checklist-de-conferência)
8. [Roteiro da demonstração ao vivo](#8-roteiro-da-demonstração-ao-vivo)
9. [Alterações que o professor pode pedir na hora](#9-alterações-que-o-professor-pode-pedir-na-hora)
10. [Perguntas do teste de autoria, com respostas](#10-perguntas-do-teste-de-autoria-com-respostas)
11. [Limitações conhecidas](#11-limitações-conhecidas)
12. [Equipe e créditos](#12-equipe-e-créditos)

---

## 1. Como compilar e executar

### Dev-C++ (como o professor corrige)

1. **Arquivo → Novo → Projeto → Console Application**, marcar **Projeto C** (não C++) e salvar o `.dev` nesta pasta.
2. Remover o `main.c` de exemplo do projeto e adicionar o `agenda.c` (botão direito no projeto → *Adicionar ao projeto*).
3. **F9** só compila; **F11** compila e executa.

### Terminal (Windows com MinGW, Linux ou macOS)

```bash
gcc -std=c99 -Wall -Wextra -o agenda agenda.c
./agenda            # no PowerShell: .\agenda.exe
```

| Parte do comando | Significado |
|---|---|
| `gcc` | o compilador: transforma o texto `.c` em programa executável |
| `-std=c99` | segue o padrão C99, ou seja, C puro (não C++) |
| `-Wall -Wextra` | mostra avisos de trechos suspeitos |
| `-o agenda` | nome do executável gerado (*output*) |

Se o gcc não mostrar nada, compilou sem erro nem aviso. Toda alteração no `.c` exige compilar de novo.

O arquivo `contatos.txt` nasce na pasta de onde o programa é executado (no Dev-C++, a pasta do projeto).

---

## 2. Requisitos do enunciado e onde cada um está no código

| # | Requisito | Onde | Como foi atendido |
|---|---|---|---|
| a | Incluir, listar, consultar, excluir, voltar ao menu e sair só na opção sair | [`main`, linhas 179–207](agenda.c#L179-L207) | Laço `do { } while(opcao != '5')` com um `switch` que chama uma função por operação |
| b | Capacidade mínima de 100 contatos | [linha 4](agenda.c#L4) | `#define MAX 100` e vetor `Contato agenda[MAX]` |
| c | Nome completo com espaços | [linha 87](agenda.c#L87) | `scanf(" %49[^\n]", ...)` lê até o Enter, com espaços |
| d | Código organizado em funções | todo o arquivo | Uma função por operação; o `main` só tem o laço e o `switch` |
| e | Consulta ou exclusão de nome inexistente mostra `Contato nao encontrado` | [linhas 132](agenda.c#L132) e [154](agenda.c#L154) | Contador `achados` na consulta; `pos == -1` na exclusão |
| f | Agenda cheia mostra `Agenda cheia` e não inclui | [linhas 80–83](agenda.c#L80-L83) | Teste feito **antes** de ler o nome |
| g | Nomes repetidos: a consulta mostra **todos** | [linhas 125–130](agenda.c#L125-L130) | O `for` percorre a agenda inteira e não para no primeiro |
| h | Listar agenda vazia sem quebrar | [linhas 101–104](agenda.c#L101-L104) | `if(total == 0)` mostra `Agenda vazia.` |
| h | Opção inexistente avisa e volta ao menu | [linha 204](agenda.c#L204) | `default` do `switch`; a opção é `char`, então uma letra não trava o programa |
| — | Nome e telefone como texto | [linhas 9–10](agenda.c#L9-L10) | `char nome[50]` e `char telefone[20]` (`47 99999-0000` tem espaço e hífen, não cabe em `int`) |

As mensagens `Contato nao encontrado` e `Agenda cheia` estão escritas exatamente como o enunciado pede. As sequências de cor ficam antes e depois do texto, e o texto em si continua igual.

---

## 3. Padrão de código exigido

| Regra do enunciado | Situação |
|---|---|
| Só C, console, compila no Dev-C++ padrão e roda no Linux/Mac | ✅ Só usa `stdio.h` e `string.h` |
| Proibido `system("cls")`, `conio.h`, `gotoxy`, `getch`, `windows.h`, `fflush(stdin)` | ✅ Nenhum deles é usado; a tela é limpa com sequência ANSI |
| Proibido C++ (`cout`, `cin`, `string`, classes) | ✅ O arquivo é `.c` |
| `stdio.h`, e outras bibliotecas só quando usadas | ✅ `string.h` é usada pelo `strcmp` |
| `int main(void)` e inteiros com `%i` | ✅ |
| Comentários `// variaveis`, `// entrada`, `// processamento`, `// saida` | ✅ Em todas as funções que leem, processam ou mostram algo |
| Funções com nomes curtos, cada uma faz uma coisa | ✅ `incluir`, `listar`, `consultar`, `excluir`, `carregar`, `gravar`, `menu`, `titulo`, `limparTela` |
| `printf` sem acento | ✅ |
| Largura do `scanf` escrita à mão (tamanho do vetor − 1) | ✅ `%49` para `[50]` e `%19` para `[20]` |
| `#define MAX` abaixo dos `#include` e usado no código | ✅ [linha 4](agenda.c#L4) |

---

## 4. Explicação do código, função por função

### Cabeçalho ([linhas 1–11](agenda.c#L1-L11))

```c
#include <stdio.h>      // printf, scanf, fopen, fprintf, fscanf, fclose
#include <string.h>     // strcmp

#define MAX 100                 // capacidade da agenda
#define ARQUIVO "contatos.txt"  // nome do arquivo de dados

typedef struct{
    char nome[50];
    char telefone[20];
}Contato;
```

- `#define` cria uma constante. Para mudar a capacidade, basta trocar essa única linha.
- `typedef struct` cria um tipo novo, `Contato`, que junta o nome e o telefone de uma pessoa. Sem struct seriam precisos dois vetores paralelos (`nomes[MAX][50]` e `telefones[MAX][20]`), com o mesmo índice representando o mesmo contato.
- `nome[50]` cabe 49 letras e mais o `'\0'`, que marca o fim do texto.

### Vetor de contatos e quantidade (`main`, [linhas 170–171](agenda.c#L170-L171))

- `Contato agenda[MAX]` são as 100 posições onde ficam os contatos.
- `int total` diz quantos contatos existem de verdade. Também é a **próxima posição livre**: com 3 contatos, os usados são 0, 1 e 2, e o próximo entra no 3.

### `main` ([linhas 168–210](agenda.c#L168-L210))

1. `total = carregar(agenda);` lê o arquivo e recupera os contatos da execução anterior.
2. `do { ... } while(opcao != '5');` repete o menu até a opção 5. Foi usado `do while` porque o menu precisa aparecer **pelo menos uma vez**.
3. `scanf(" %c", &opcao);` lê um caractere.
   - A opção é `char`, e não `int`, para que uma letra digitada não trave o programa: com `%i`, uma letra fica presa na entrada e vira um laço infinito.
   - O espaço antes do `%c` pula o Enter que sobrou da leitura anterior.
4. `switch(opcao)` usa `case '1'` com aspas simples porque compara com o **caractere** `'1'`, não com o número 1.
5. Depois de incluir ou excluir, `gravar(agenda, total)` salva no arquivo.
6. `default` pega qualquer outra tecla e avisa `Opcao invalida.`

### `incluir` ([linhas 79–94](agenda.c#L79-L94))

- **Recebe** a agenda e o total. **Devolve** o novo total.
- Primeiro testa `total >= MAX`. Se estiver cheia, mostra `Agenda cheia` e devolve `total` sem mudar nada. O teste vem **antes** da leitura para não pedir um nome que não vai ser guardado.
- Lê o nome em `agenda[total].nome`, que é a primeira posição livre.
- `scanf(" %49[^\n]", ...)`:
  - **espaço antes do `%`**: pula o Enter que sobrou da opção do menu e não aceita linha vazia;
  - **`[^\n]`**: aceita qualquer caractere menos o Enter, por isso lê nomes com espaços (com `%s` o `scanf` pararia no primeiro espaço: "Ana Paula" viraria só "Ana");
  - **`49`**: no máximo 49 letras, porque o vetor tem 50 e a última posição é do `'\0'`.
- Devolve `total + 1`, porque agora há um contato a mais.

### `listar` ([linhas 97–111](agenda.c#L97-L111))

- Se `total == 0`, avisa `Agenda vazia.` e sai com `return;`, que numa função `void` só encerra a função.
- O `for(i = 0; i < total; i++)` mostra cada contato. Mostra `i + 1` para o usuário ver a numeração a partir de 1, enquanto o vetor começa em 0.
- `%3i` mostra o número com largura 3, alinhado à direita, para a lista ficar alinhada.

### `consultar` ([linhas 114–134](agenda.c#L114-L134))

- Lê o nome procurado em `busca`.
- O `for` percorre **todos** os contatos. `strcmp(a, b) == 0` quer dizer que os textos são iguais.
- Texto não se compara com `==`, porque o `==` compararia o lugar dos vetores na memória, não as letras.
- Cada contato achado é mostrado e soma 1 em `achados`. Como o laço não para no primeiro, nomes repetidos aparecem todos.
- No fim, se `achados == 0`, mostra `Contato nao encontrado`.

### `excluir` ([linhas 137–166](agenda.c#L137-L166))

1. **Acha a posição.**
   - `pos` começa em `-1`, um valor que nunca é uma posição válida e funciona como valor de parada: quer dizer "ainda não achei".
   - O `for(i = 0; i < total && pos == -1; i++)` para assim que achar, porque `pos` deixa de ser `-1`. Por isso exclui o **primeiro** contato com aquele nome.
2. **Não achou?** Mostra `Contato nao encontrado` e devolve `total` sem mudar nada.
3. **Desloca para trás.**
   - `for(i = pos; i < total - 1; i++) agenda[i] = agenda[i + 1];` faz cada contato depois do excluído ocupar a posição anterior.
   - O limite é `total - 1` porque o laço lê `i + 1`. Se fosse até `total`, leria uma posição além do último contato.
   - Com struct, `agenda[i] = agenda[i + 1]` copia o contato inteiro, nome e telefone, de uma vez. Com vetores de `char` isso não funciona: seria preciso copiar letra por letra até o `'\0'`.
4. Devolve `total - 1`. O último contato fica duplicado na posição `total - 1` antiga, mas isso não importa: como o total diminuiu, essa posição deixou de ser lida e vai ser sobrescrita na próxima inclusão.

Exemplo: excluir B de `[A, B, C, D]`, com total 4.

| Passo | Vetor | Total |
|---|---|---|
| Antes | A, **B**, C, D | 4 |
| `i = 1`: `agenda[1] = agenda[2]` | A, C, C, D | 4 |
| `i = 2`: `agenda[2] = agenda[3]` | A, C, D, D | 4 |
| `return total - 1` | A, C, D, ~~D~~ | 3 |

### `carregar` ([linhas 38–57](agenda.c#L38-L57))

- `FILE *arq;` é o tipo que o `stdio.h` usa para representar um arquivo aberto. O `*` faz parte do jeito de declarar arquivos em C.
- `fopen(ARQUIVO, "r")` abre para **leitura**. Se o arquivo não existe (primeira execução), devolve `NULL`. Nesse caso a função devolve 0 e o programa começa com a agenda vazia, sem quebrar.
- `fscanf` é o `scanf` que lê do arquivo, no mesmo formato: o nome numa linha, o telefone na seguinte. Ele devolve quantos campos conseguiu ler. Se não vier `2`, o arquivo acabou, e o laço para.
- `total < MAX` vem **primeiro** no `&&`. Se a agenda já estiver cheia, o `&&` nem executa o `fscanf` (curto-circuito), e assim nunca se escreve além do vetor.
- `fclose(arq)` fecha o arquivo.

### `gravar` ([linhas 60–76](agenda.c#L60-L76))

- `fopen(ARQUIVO, "w")` abre para **escrita**. O modo `"w"` apaga o conteúdo anterior e recria o arquivo. Como sempre se grava a agenda inteira, o arquivo fica igual à memória.
- `fprintf(arq, "%s\n%s\n", ...)` é o `printf` que escreve no arquivo, com uma linha para o nome e outra para o telefone.
- `fclose(arq)` é obrigatório. Sem ele, parte dos dados pode ficar presa na memória e não chegar ao arquivo.
- Se o `fopen` devolver `NULL` (pasta sem permissão, por exemplo), avisa e não grava.

### `limparTela`, `titulo`, `menu` ([linhas 14–35](agenda.c#L14-L35))

São as funções do visual. Estão explicadas em [5.3](#53-melhorias-visuais-portáveis-ansi).

---

## 5. Bônus implementados

### 5.1 Gravação e leitura em arquivo (até 2,0)

- **Quando lê:** uma vez, quando o programa abre (`carregar`).
- **Quando grava:** depois de cada inclusão e de cada exclusão (`gravar`).
- **Primeira execução sem arquivo:** o `fopen` devolve `NULL`, e o programa começa vazio. O arquivo é criado na primeira inclusão.
- **Formato do `contatos.txt`:**
  ```
  Ana Paula Souza
  47 99999-0000
  Joao da Silva
  47 98888-1111
  ```

### 5.2 `typedef struct` (até 1,0)

- O tipo `Contato` junta nome e telefone, e `agenda[i].nome` acessa o nome do contato `i`.
- As vantagens sobre vetores paralelos:
  - não existe risco de mover o nome sem mover o telefone;
  - as funções recebem um parâmetro só (`Contato agenda[]`);
  - a exclusão vira uma linha (`agenda[i] = agenda[i + 1]`).

### 5.3 Melhorias visuais portáveis (ANSI) (até 1,0)

Sequências de escape são textos especiais que o terminal entende como comandos, e não como letras. Começam com `\033[`, em que `\033` é o caractere ESC: 27 em decimal, escrito 33 em octal.

| Sequência | Efeito | Onde |
|---|---|---|
| `\033[2J` | apaga a tela | `limparTela` |
| `\033[H` | leva o cursor para a linha 1, coluna 1 | `limparTela` |
| `\033[1;37;44m` | negrito + letra branca + fundo azul | barra de título |
| `\033[36m` | letra ciano | moldura do menu |
| `\033[31m` / `\033[32m` / `\033[33m` | vermelho (erro) / verde (sucesso) / amarelo (aviso) | mensagens |
| `\033[1m` | negrito | cabeçalho da lista |
| `\033[0m` | volta ao normal | depois de cada cor |

- **Moldura e barra de status:** a moldura do menu é desenhada com `+`, `-` e `|`. A última linha mostra quantos contatos existem (`%3i de %3i contatos`). O `%3i` reserva sempre 3 espaços, para a borda não sair do lugar quando o número muda.
- **Ordem na tela:** a tela é limpa logo depois que a opção é escolhida. Assim o resultado da operação aparece embaixo do título, e o menu vem logo abaixo dele.
- **Por que é portável:** é só texto saindo pelo `printf`. Quem interpreta é o terminal, e o padrão ANSI é entendido por terminais Linux, macOS e Windows 10/11. Já o `system("cls")` só funciona no Windows (no Linux o comando é `clear`), e `conio.h`/`gotoxy` nem existem fora do Windows.

---

## 6. Nota esperada

| Item | Pontos |
|---|---|
| Base (compila, menu, inclusão, listagem, consulta, exclusão) | 7,0 |
| Arquivo | até 2,0 |
| `typedef struct` | até 1,0 |
| Visual ANSI | até 1,0 |
| **Teto** | **11,0, limitado a 10,0** |

O ponto que sobra é margem: se um bônus não for bem explicado e sair da soma, a nota ainda pode chegar a 10.

**Atenção, porque esta é a parte que decide a nota:**
- No teste de autoria, cada uma das 5 perguntas errada ou sem resposta tira **2,0**.
- Um bônus que **ninguém** da equipe sabe explicar sai da soma.
- Os três integrantes precisam saber explicar **qualquer** linha deste arquivo, porque as perguntas são sorteadas e a ordem de resposta é definida pelo professor.

---

## 7. Checklist de conferência

Item por item do enunciado, rodado numa pasta limpa, só com o `.c`:

| # | Teste | Resultado esperado |
|---|---|---|
| 1 | Incluir 3 e listar | Aparecem na ordem de entrada |
| 2 | Consultar nome existente e inexistente | Mostra o contato / `Contato nao encontrado` |
| 3 | Dois contatos com o mesmo nome e consultar | Mostra os dois |
| 4 | Excluir o do meio e listar | Sem buraco e sem repetição |
| 5 | Excluir nome inexistente | `Contato nao encontrado` |
| 6 | Listar com a agenda vazia | `Agenda vazia.`, sem quebrar |
| 7 | Digitar `9` ou `x` no menu | `Opcao invalida.` e volta ao menu |
| 8 | Trocar para `#define MAX 3` e incluir 4 | O 4º mostra `Agenda cheia` |
| 9 | Apagar `contatos.txt`, abrir, incluir, sair e abrir de novo | Funciona sem o arquivo e o contato reaparece |

Todos os itens foram testados com um script automático e passaram.

---

## 8. Roteiro da demonstração ao vivo

1. Apagar o `contatos.txt`, para mostrar que a primeira execução funciona sem arquivo.
2. Listar a agenda vazia.
3. Incluir "Ana Paula Souza", "Joao da Silva" e outra "Ana Paula Souza", com telefone diferente.
4. Listar.
5. Consultar "Ana Paula Souza" (aparecem as duas) e "Carlos" (`Contato nao encontrado`).
6. Excluir "Joao da Silva" e listar, para mostrar que não ficou buraco.
7. Excluir "Ninguem" (`Contato nao encontrado`).
8. Digitar `x` no menu (`Opcao invalida.`).
9. Sair, abrir de novo e listar: os contatos continuam lá.
10. Abrir o `contatos.txt` no bloco de notas e mostrar o formato.

---

## 9. Alterações que o professor pode pedir na hora

| Pedido | O que mudar |
|---|---|
| Trocar a capacidade para 3 | [linha 4](agenda.c#L4): `#define MAX 3`. Depois compilar e incluir 4 contatos. |
| Mudar a mensagem de agenda cheia | [linha 81](agenda.c#L81): trocar o texto entre `\033[31m` e `\033[0m` |
| Mudar o nome do arquivo | [linha 5](agenda.c#L5): `#define ARQUIVO "agenda.txt"` |
| Aceitar nomes maiores (ex.: 80 letras) | [linha 9](agenda.c#L9) `nome[81]` e trocar **todos** os `%49` por `%80` ([linhas 51](agenda.c#L51), [87](agenda.c#L87), [122](agenda.c#L122), [145](agenda.c#L145)); `busca[81]` em `consultar` e `excluir` |
| Trocar a cor do título | [linha 20](agenda.c#L20): `44` (fundo azul) por `41` (vermelho), `42` (verde) etc. |
| Mostrar quantos contatos foram achados na consulta | depois do `for` em `consultar`: `printf("%i encontrado(s)\n", achados);` |
| Tirar o visual | apagar o conteúdo de `limparTela` e `titulo` e as sequências `\033[...m` dos `printf` |

Depois de qualquer alteração: **salvar, compilar (F9/F11) e testar**.

---

## 10. Perguntas do teste de autoria, com respostas

Treinem assim: leiam a pergunta, respondam em voz alta em até 2 minutos, e só depois abram a resposta.

### Leitura de texto

<details><summary>Por que o nome é lido com <code>%49[^\n]</code> e não com <code>%s</code>?</summary>

O `%s` para no primeiro espaço: "Ana Paula Souza" viraria só "Ana", e "Paula Souza" sobraria para a próxima leitura. O `[^\n]` aceita tudo menos o Enter, então lê o nome completo.
</details>

<details><summary>Por que 49, se o vetor tem 50?</summary>

A última posição é do `'\0'`, que marca o fim do texto. São 49 letras + `'\0'` = 50. Se o `scanf` pudesse ler 50 letras, o `'\0'` seria escrito fora do vetor.
</details>

<details><summary>Para que serve o espaço antes do <code>%</code> no <code>scanf(" %49[^\n]")</code>?</summary>

Ele pula o Enter que ficou na entrada depois que a opção do menu foi digitada. Sem o espaço, o `scanf` leria esse Enter como um nome vazio e não esperaria o usuário digitar. O `%[` e o `%c` não pulam espaços e Enter sozinhos.
</details>

<details><summary>Por que o telefone é texto e não <code>int</code>?</summary>

Telefone tem espaço e hífen (`47 99999-0000`), não se faz conta com ele, e pode começar com zero. Além disso, um número de 11 dígitos não cabe em `int`.
</details>

<details><summary>Por que não dá para comparar nomes com <code>==</code>?</summary>

Nome é um vetor de `char`. O `==` compararia o endereço dos vetores na memória, não as letras. O `strcmp` compara letra por letra e devolve 0 quando os textos são iguais.
</details>

### Menu

<details><summary>Por que a opção é <code>char</code> e não <code>int</code>?</summary>

Se fosse `int` lido com `%i` e o usuário digitasse uma letra, o `scanf` não conseguiria ler, a letra ficaria presa na entrada e o menu repetiria para sempre. Com `char`, qualquer tecla é aceita, e o `default` avisa que a opção é inválida.
</details>

<details><summary>Por que <code>do while</code> e não <code>while</code>?</summary>

O menu precisa aparecer pelo menos uma vez antes de testar a opção. O `do while` executa primeiro e testa depois. Com `while`, a variável `opcao` seria testada antes de ser lida.
</details>

<details><summary>Por que <code>case '1'</code> com aspas?</summary>

A opção é `char`, então se compara com o caractere `'1'` (código 49 na tabela ASCII), não com o número 1.
</details>

<details><summary>O que o <code>break</code> faz no <code>switch</code>?</summary>

Sai do `switch`. Sem ele, o programa continuaria executando o `case` seguinte: incluir e, logo depois, listar, por exemplo.
</details>

### Funções e parâmetros

<details><summary>Por que o <code>total</code> volta ao <code>main</code> pelo <code>return</code> e o vetor não precisa?</summary>

O vetor passado por parâmetro é o **mesmo** vetor do `main`: a função mexe direto nele. Já o `total` é uma variável comum, e a função recebe uma **cópia** do valor. Mudar a cópia não muda o original, por isso o novo valor volta pelo `return` e o `main` guarda em `total = incluir(agenda, total);`.
</details>

<details><summary>O que cada função recebe e devolve?</summary>

| Função | Recebe | Devolve |
|---|---|---|
| `incluir`, `excluir` | agenda, total | novo total (`int`) |
| `listar`, `consultar`, `gravar` | agenda, total | nada (`void`) |
| `carregar` | agenda | quantos leu (`int`) |
| `menu` | total | nada |
</details>

<details><summary>Para que serve o <code>#define MAX</code>?</summary>

A capacidade fica escrita num lugar só. O tamanho do vetor, o teste de agenda cheia, o limite da leitura do arquivo e a barra de status usam `MAX`. Trocando a linha 4, tudo muda junto.
</details>

### Consulta e exclusão

<details><summary>Como a consulta mostra todos os nomes repetidos?</summary>

O `for` vai de 0 até `total - 1` sem parar no primeiro que acha. Cada vez que o `strcmp` dá 0, mostra o contato e soma 1 em `achados`.
</details>

<details><summary>Para que serve a variável <code>achados</code>?</summary>

Para saber, no fim do laço, se algum contato foi encontrado. Se continuar 0, mostra `Contato nao encontrado`. A mensagem não pode ficar dentro do laço, porque apareceria uma vez para cada nome diferente.
</details>

<details><summary>O que acontece com os contatos que vêm depois do excluído?</summary>

Cada um anda uma posição para trás (`agenda[i] = agenda[i + 1]`), do excluído até o fim. Assim não fica buraco no vetor, e depois o total diminui em 1.
</details>

<details><summary>Por que <code>pos</code> começa em <code>-1</code>?</summary>

-1 nunca é uma posição válida do vetor, que começa em 0. Então `pos == -1` quer dizer "não achei". Serve para parar a busca quando acha e para saber se tem que mostrar `Contato nao encontrado`.
</details>

<details><summary>Por que o laço de deslocamento vai até <code>total - 1</code>?</summary>

Dentro do laço se lê `agenda[i + 1]`. Na última volta, `i` vale `total - 2` e `i + 1` vale `total - 1`, que é o último contato. Se fosse até `total`, leria uma posição sem contato.
</details>

<details><summary>E se o excluído for o último?</summary>

Aí `pos` vale `total - 1`, o laço `for(i = pos; i < total - 1; ...)` não executa nenhuma vez, e só o total diminui. O contato some, porque aquela posição deixa de ser lida.
</details>

<details><summary>Se houver dois contatos com o mesmo nome, qual é excluído?</summary>

O primeiro. O laço de busca para quando `pos` deixa de ser `-1`. Para excluir o outro, basta excluir de novo.
</details>

<details><summary>Por que <code>for</code> e não <code>while</code> nesses laços?</summary>

Os laços percorrem posições com começo, fim e passo conhecidos: começa em 0 (ou `pos`), vai até `total` (ou `total - 1`) e anda de 1 em 1. O `for` junta as três coisas numa linha. Já em `carregar` se usa `while`, porque não se sabe quantos contatos há no arquivo: o laço repete enquanto conseguir ler.
</details>

### Arquivo

<details><summary>O que acontece na primeira execução, sem o arquivo?</summary>

O `fopen(ARQUIVO, "r")` devolve `NULL`. A função `carregar` testa isso e devolve 0, e o programa começa com a agenda vazia, sem erro. O arquivo é criado na primeira inclusão, pelo `gravar`.
</details>

<details><summary>Quando o programa lê e quando grava?</summary>

Lê uma vez, ao abrir (`carregar` no começo do `main`). Grava depois de cada inclusão e de cada exclusão (`gravar` nos `case '1'` e `case '4'`).
</details>

<details><summary>O que o modo <code>"w"</code> faz?</summary>

Abre para escrita e apaga o que havia antes, criando o arquivo se ele não existir. Como a agenda inteira é gravada toda vez, o arquivo sempre fica igual ao que está na memória.
</details>

<details><summary>E se faltar o <code>fclose</code>?</summary>

O `fprintf` guarda os dados numa área de memória temporária (buffer) e só escreve de vez no arquivo ao fechar. Sem o `fclose`, a gravação pode ficar incompleta. Também é bom fechar para liberar o arquivo.
</details>

<details><summary>Por que <code>fscanf(...) == 2</code>?</summary>

O `fscanf` devolve quantos campos conseguiu ler. Cada contato tem 2 (nome e telefone). Se vier outro número, o arquivo acabou ou está incompleto, e o laço para.
</details>

<details><summary>Por que <code>total &lt; MAX</code> vem antes do <code>fscanf</code> no <code>while</code>?</summary>

Por causa do curto-circuito do `&&`: se a primeira parte é falsa, a segunda nem é executada. Com a agenda cheia, o `fscanf` não roda e nada é escrito fora do vetor.
</details>

<details><summary>O que é <code>FILE *arq</code>?</summary>

É a variável que representa o arquivo aberto. O tipo `FILE *` vem do `stdio.h` e é o que `fopen` devolve e o que `fprintf`, `fscanf` e `fclose` recebem. O `*` faz parte do tipo: é a forma padrão de trabalhar com arquivos em C.
</details>

### Struct

<details><summary>Por que struct em vez de vetores paralelos?</summary>

O nome e o telefone ficam juntos numa variável só. Isso evita mexer num sem mexer no outro, deixa as funções com menos parâmetros, e com `=` se copia o contato inteiro.
</details>

<details><summary>O que <code>agenda[i].nome</code> acessa?</summary>

O campo `nome` do contato que está na posição `i` do vetor. O `[i]` escolhe o contato e o `.nome` escolhe o campo.
</details>

<details><summary>O que <code>agenda[i] = agenda[i + 1]</code> copia?</summary>

O contato inteiro: os 50 caracteres do nome e os 20 do telefone. Entre structs do mesmo tipo o `=` funciona. Entre vetores de `char` não funciona, e seria preciso copiar letra por letra até o `'\0'`.
</details>

### Visual

<details><summary>O que faz <code>\033[2J\033[H</code>?</summary>

`\033` é o caractere ESC, que avisa o terminal de que vem um comando. `[2J` apaga a tela inteira e `[H` leva o cursor para a linha 1, coluna 1.
</details>

<details><summary>Por que isso é portável e o <code>system("cls")</code> não?</summary>

As sequências ANSI são só texto impresso com `printf`, e quem as entende é o terminal, seguindo um padrão que Linux, macOS e Windows 10/11 seguem. O `system("cls")` manda o sistema executar o comando `cls`, que só existe no Windows (no Linux é `clear`).
</details>

<details><summary>Por que <code>%3i</code> na barra de status?</summary>

Reserva sempre 3 espaços para o número, alinhado à direita. Assim, de 9 para 10 contatos, a borda da moldura continua no mesmo lugar.
</details>

<details><summary>Por que todo texto colorido termina com <code>\033[0m</code>?</summary>

A cor continua valendo até ser desligada. Sem o `\033[0m`, todo o resto da tela ficaria colorido.
</details>

### "Defeitos" que não existem

No teste, uma pergunta pode apontar um erro que não existe. Quem escreveu o código percebe e explica por que está certo.

<details><summary>"Depois de excluir, o último contato fica duplicado no vetor. Isso é um erro?"</summary>

Não. A cópia fica numa posição além do novo total. Como todas as funções só percorrem até `total`, ela nunca é mostrada nem gravada, e é sobrescrita na próxima inclusão.
</details>

<details><summary>"A consulta para no primeiro nome que encontra, então não mostra os repetidos."</summary>

Não para. O `for` da consulta só tem `i < total` como condição, sem nenhuma parada quando acha. Quem para no primeiro é a **exclusão**, de propósito (`&& pos == -1`).
</details>

<details><summary>"Se o arquivo não existir, o programa quebra."</summary>

Não quebra. O `if(arq == NULL)` em `carregar` trata isso e devolve 0, e a agenda começa vazia.
</details>

<details><summary>"Com a agenda cheia, o <code>gravar</code> depois do <code>incluir</code> grava lixo."</summary>

Não grava. Com a agenda cheia, o `incluir` devolve o mesmo `total`, e o `gravar` regrava exatamente os mesmos contatos de antes.
</details>

<details><summary>"Falta o <code>&amp;</code> no <code>scanf</code> do nome."</summary>

Não falta. Vetor de `char` já é passado como endereço, então não leva `&`. Só a variável simples `opcao` precisa do `&` (`scanf(" %c", &opcao)`).
</details>

---

## 11. Limitações conhecidas

- **Nome com mais de 49 letras:** o excesso fica na entrada e vai parar na leitura do telefone. O enunciado não exige tratar isso, e o vetor tem folga para nomes comuns.
- **Console antigo do Windows (anterior ao 10):** as cores aparecem como símbolos soltos (`←[36m`), mas o programa continua funcionando. Testar no computador da apresentação.
- **Busca exata:** a consulta diferencia maiúsculas de minúsculas e precisa do nome completo ("ana" não acha "Ana").

---

## 12. Equipe e créditos

**Equipe**

- Integrante 1
- Integrante 2
- Integrante 3

**Créditos**

Trabalho baseado no enunciado "Agenda de Contatos" da disciplina Fundamentos de Programação, prof. Manfred Heil Junior ([Escalada.dev](https://escalada.dev/modelos/fundamentos-de-programacao/agenda-de-contatos/)).
