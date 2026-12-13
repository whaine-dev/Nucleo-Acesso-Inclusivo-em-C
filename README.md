<img width="480" height="268" alt="Code Developer GIF by Mavi Media" src="https://github.com/user-attachments/assets/23fc7f0b-6dad-4e61-93a0-e22d4db0fc98" />
<img width="480" height="268" alt="Code Developer GIF by Mavi Media" src="https://github.com/user-attachments/assets/7393deb1-f4b0-497d-9fca-a0ff13fe2f92" />
<img width="480" height="268" alt="Code Developer GIF by Mavi Media" src="https://github.com/user-attachments/assets/d56604e7-4fc6-4593-b4f8-c98ff8200318" />

# MINI PROJETO

**Professor:** Ameliara Freire Santos

## 1. Desenvolva um programa em linguagem C

Desenvolva um programa em linguagem C para auxiliar o Núcleo Acesso Inclusivo a organizar o cadastro e o acompanhamento de solicitações de acessibilidade e inclusão. O sistema deverá registrar as solicitações, acompanhar seu status e gerar listagens para apoiar o atendimento às pessoas atendidas pela instituição.

O sistema deve possuir as seguintes funcionalidades:

- **Cadastro de solicitações** — registrar cada solicitação em arquivo. Dados: código da solicitação, nome da pessoa solicitante, matrícula ou identificador institucional (quando houver), faixa etária, tipo de necessidade de acessibilidade (1–Mobilidade; 2–Visual; 3–Auditiva; 4–Intelectual/aprendizagem; 5–Comunicação; 6–Outra), recurso ou adaptação solicitada, setor/curso relacionado, data de abertura e prioridade (1–Baixa; 2–Média; 3–Alta).

- **Categoria de atendimento** — classificar a solicitação em uma ou mais categorias: tecnologia assistiva, acessibilidade física, material acessível, comunicação acessível, adaptação pedagógica ou atendimento especializado. O sistema deverá permitir informar mais de uma categoria por solicitação.

- **Acompanhamento de status** — cada solicitação deverá ter um status: 1–Recebida; 2–Em análise; 3–Em atendimento; 4–Concluída; 5–Indeferida. O sistema deverá permitir atualizar o status e registrar uma observação sobre o andamento.

- **Edição e remoção** — permitir localizar uma solicitação pelo código, alterar seus dados e remover um registro quando necessário.

- **Listagens e consultas** — disponibilizar listagem geral, listagem por tipo de necessidade, por categoria de atendimento, por prioridade e por status.

- **Indicadores** — apresentar o total de solicitações cadastradas, quantas estão em aberto (recebidas, em análise ou em atendimento), quantas foram concluídas e o percentual de conclusão. Se não houver solicitações cadastradas, o programa deverá evitar divisão por zero.

- **Organização em arquivo** — os dados deverão ser gravados em arquivo e carregados quando o programa iniciar, para que os registros permaneçam disponíveis entre execuções.

**Observação sobre inclusão e privacidade:** solicite apenas dados necessários ao acompanhamento. Evite registrar diagnóstico médico ou informações sensíveis que não sejam indispensáveis. Use linguagem respeitosa e não discriminatória.

---

## Tela Inicial

**NÚCLEO ACESSO INCLUSIVO**

```text
1 – Cadastrar solicitação
2 – Editar solicitação
3 – Remover solicitação
4 – Listagem geral
5 – Listagem por tipo de necessidade
6 – Listagem por categoria de atendimento
7 – Listagem por prioridade
8 – Listagem por status
9 – Consultar indicadores
0 – Sair
```

## Tela de Cadastro da Solicitação

| Campo | Informação |
|---|---|
| Código da solicitação: | ________________________ |
| Nome da pessoa solicitante: | ________________________ |
| Matrícula/identificador (se houver): | ________________________ |
| Faixa etária: | ________________________ |
| Tipo de necessidade (1 a 6): | ________________________ |
| Recurso/adaptação solicitada: | ________________________ |
| Setor/curso relacionado: | ________________________ |
| Data de abertura: | ____/____/________ |
| Prioridade (1-baixa/2-média/3-alta): | ________________________ |
| Categoria(s) de atendimento: | ________________________ |
| Status (1 a 5): | ________________________ |
| Observação do andamento: | ________________________ |

---

## Tela da Listagem Geral

| Código | Solicitante | Tipo | Categoria | Prioridade | Status |
|---|---|---|---|---|---|
| 00001 | Nome da pessoa | Visual | Material acessível | Média | Em análise |
| 00002 | Nome da pessoa | Mobilidade | Acessibilidade física | Alta | Em atendimento |
| 00003 | Nome da pessoa | Auditiva | Comunicação acessível | Baixa | Concluída |

**Listagem geral:** exibir todas as solicitações com código, solicitante, tipo de necessidade, categoria, prioridade e status.

Permitir retornar ao menu principal após a consulta.

## Tela de Indicadores

| Indicador | Resultado |
|---|---|
| Total de solicitações | XXXX |
| Solicitações em aberto | XXXX |
| Solicitações concluídas | XXXX |
| Percentual de conclusão | XX,XX% |

---

## Requisitos técnicos e observações

- O sistema deverá ser desenvolvido **exclusivamente na linguagem C**. Não serão aceitos programas desenvolvidos em C++, Java, Python ou qualquer outra linguagem.

- O arquivo-fonte entregue deverá ter extensão `.c`. Arquivos-fonte com outras extensões não serão aceitos.

- O programa deverá utilizar estruturas de programação adequadas, como funções, estruturas condicionais, laços de repetição, vetores e/ou registros (`struct`), conforme a solução adotada.

- A persistência dos dados deverá ser implementada por meio de arquivos manipulados pela linguagem C.

- Utilize nomes de variáveis significativos e mantenha o código organizado e comentado quando necessário.

- Não serão aceitas cópias. Trabalhos iguais estarão sujeitos à nota zero.

- O sistema deve apresentar mensagens claras, opções numeradas e validação básica das entradas.

---

## Entrega

**Código-fonte em linguagem C (`.c`), acompanhado de evidências de execução ou demonstração das funcionalidades solicitadas, conforme orientação do professor.**



## 👥 Divisão de Tarefas

| Integrante | Responsabilidades |
|---|---|
| **Guilherme** | Tarefa 1 – Cadastrar solicitação |
| **Whaine** | Tarefa 2 – Editar solicitação<br>Tarefa 3 – Remover solicitação<br>Correção do código-base |
| **Álvaro** | Tarefa 4 – Listagem geral<br>Tarefa 5 – Listagem por tipo de necessidade |
| **Ítalo** | Tarefa 6 – Listagem por categoria de atendimento<br>Tarefa 7 – Listagem por prioridade |
| **Felipe** | Tarefa 8 – Listagem por status<br>Tarefa 9 – Indicadores |

![Programando](https://i.giphy.com/iIqmM5tTjmpOB9mpbn.gif)
