# Referência de sintaxe

Esse documento descreve, para fins de referência, a gramática da linguagem perdiz. O
formato utilizado para descrição consiste essencialmente em EBNF, com as seguintes adições
e convenções simples:

* Não terminais são escritos em letra minúscula;
* Tokens que correspondem a um único lexema são representados pelo lexema entre aspas simples;
* Os demais tokens (listados na próxima seção) são representados por seus nomes, escritos em maiúsculas;
* Formas sentenciais delimitadas por chaves (`{}`) podem aparecer repetidos zero ou mais vezes;
* Já as delimitadas por colchetes (`[]`) são opcionais.

## Tokens

Os seguintes tokens são reconhecidos:

* `IDENT`: identificadores comuns;
* `CONST`: identificadores de constantes;
* `INTEIRO`: números inteiros;
* `REAL`: números reais;
* `LOGICO`: verdadeiro ou falso;
* `TEXTO`: _strings_;
* `CARAC`: caracteres literais.

Os demais tokens correspondem a um único lexema cada um.

O 'token' fictício `ID` será utilizado em posições onde tanto `IDENT` quanto `CONST` possam aparecer;
note que a escolha adotada pelo usuário poderá ter implicações semânticas. Na instrução `seja`, por
exemplo, o uso de CONST faz com que uma constante seja declarada em vez de uma variável. Além disso,
em posições da gramática onde `IDENT` estiver especificado, `CONST` também será aceito, mas resultará na
emissão de um aviso (exceto nos laços `para`, onde será emitido um erro específico).

## Expressões, valores e tipos

```
expressão ->
  rval
| função
| una expressão
| expressão bin expressão
| '(' expressão ')'
| expressão '->' apenas_tipo
| literal_estrutura

rval ->
  INTEIRO
| REAL
| LOGICO
| TEXTO
| CARAC
| lval

lval ->
  ID
| lval '.' ID
| lval '[' expressão ']'

arg    -> [ID '='] expressão
função -> lval '(' arg {',' arg} [','] ')'
una    -> '+' | '-' | 'não'
bin    ->
  '+'  | '-' | '*'  | '/'  | '//' | '%'
| '<'  | '>' | '<=' | '>=' | '!=' | '=='
| 'e'  | 'ou'

apenas_tipo ->
  'inteiro'
| 'real'
| 'lógico'
| 'caractere'
| 'texto'
| '[' expressão ']' apenas_tipo
| ID

tipo -> ':' apenas_tipo
```

## Instruções em geral

```
programa -> {instrução_global}
instrução_global ->
  seja
| declara_função
| estrutura

instrução ->
  seja
| atribuição
| função
| se_senão
| escolha
| enquanto
| para
| bloco
| 'pare'
| 'continue'

bloco   -> '{' {instrução {';'}} [retorne] '}'
retorne -> 'retorne' expressão {';'}
```

## Declarações e atribuição

```
seja      -> 'seja' seja_decl {',' seja_decl}
seja_decl -> ID [tipo] ['=' inicializador]

inicializador ->
  expressão
| literal_vetor

campo -> ID '=' expressão
literal_vetor     -> '[' [expressão {',' expressão} [',']] ']'
literal_estrutura -> ID '{' [campo {',' campo} [',']] '}'

ids -> ID {',' ID}
parâmetros     -> ids tipo {',' ids tipo} [',' '*'] [',']
declara_função -> 'função' ['externa'] IDENT '(' parâmetros ')' apenas_tipo [bloco]

estrutura -> 'estrutura' IDENT '{' atributos '}'
atributos -> {ids tipo}

atribuição -> lval '=' expressão
```

## Condicionais

```
se_senão -> 'se' expressão bloco
            {'senão' 'se' expressão bloco}
            ['senão' bloco]

escolha -> 'escolha' lval '{' {caso} '}'
caso    ->
  'caso' expressão [bloco]
| 'caso' expressão [bloco_escolha]
| 'padrão' bloco

bloco_escolha -> ':' {instrução {';'}} ( 'pare' | retorne )
```

## Estruturas de repetição

```
enquanto -> 'enquanto' expressão bloco

para       -> 'para' regra_para
atualiza   -> atribuição | função
regra_para ->
  IDENT 'de' expressão 'até' expressão ['passo'] expressão
| IDENT '='  expressão ','   expressão ',' atualiza
| 'cada' regra_para_cada {',' regra_para_cada} [',']

regra_para_cada -> ['reverso'] ID '<-' lval
```
