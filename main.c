#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main();

void inicio()
{
  printf("================================\n");
  printf("   Controle de Estoque\n");
  printf("================================\n");
  printf("Selecione uma opção:\n");
  printf("1. Adicionar Item\n");
  printf("2. Remover Item\n");
  printf("3. Listar Estoque\n");
  printf("4. Sair\n");
  printf("Opção: ");
}

void sair()
{
  printf("Obrigado por usar o Controle de Estoques! Até a próxima.\n");
  exit(0);
}

void verificar()
{
  printf("Deseja realizar outra operação? (s/n): ");
  char resposta;
  scanf(" %c", &resposta);
  if (resposta == 's' || resposta == 'S')
  {
    main();
  }
  else
  {
    sair();
  }
}

void adicionar()
{
  char nome[100];
  int quantidade;
  printf("Digite o nome do item: ");
  scanf("%s", nome);
  printf("Digite a quantidade: ");
  scanf("%d", &quantidade);

  FILE *arquivo = fopen("estoque.txt", "a");
  fputs(nome, arquivo);
  fputs("\n", arquivo);
  fprintf(arquivo, "%d\n", quantidade);
  fclose(arquivo);

  printf("Item adicionado com sucesso!\n");

  verificar();
}

void remover()
{
  char nome[100];
  printf("Digite o nome do item a ser removido: ");
  scanf("%s", nome);
  int quantidade;
  printf("Digite a quantidade a ser removida: ");
  scanf("%d", &quantidade);

  FILE *arquivo = fopen("estoque.txt", "r");

  FILE *temp = fopen("temp.txt", "w");
  char item[100];
  int qtd;
  int encontrado = 0;

  while (fscanf(arquivo, "%s %d", item, &qtd) != EOF)
  {
    if (strcmp(item, nome) == 0)
    {
      if (qtd >= quantidade)
      {
        qtd -= quantidade;
        encontrado = 1;
      }
      else
      {
        printf("Estoque insuficiente. Quantidade disponível: %d.\n", qtd);
        fclose(arquivo);
        fclose(temp);
        remove("temp.txt");
        verificar();
        return;
      }
    }
    if (qtd > 0)
    {
      fprintf(temp, "%s %d\n", item, qtd);
      printf("Quantidade atualizada com sucesso!\n");
    }
    else
    {
      printf("Item removido do estoque. \n");
    }
  }

  fclose(arquivo);
  fclose(temp);

  if (encontrado)
  {
    remove("estoque.txt");
    rename("temp.txt", "estoque.txt");
  }
}

void listar()
{
  FILE *arquivo = fopen("estoque.txt", "r");
  if (arquivo == NULL)
  {
    printf("O estoque está vazio.\n");
    verificar();
  }
  else
  {
    printf("=============================\n");
    printf("        Estoque Atual\n");
    printf("=============================\n");

    char nome[100];
    int quantidade;
    while (fscanf(arquivo, "%s %d", nome, &quantidade) != EOF)
    {
      printf("Item: %s\n", nome);
      printf("Quantidade: %d\n", quantidade);
    }
    fclose(arquivo);
  }
}

int main()
{
  inicio();
  int opcao;
  while (scanf("%d", &opcao) != 1)
  {
    printf("Opção inválida! Tente novamente.\n");

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
      ;

    printf("Opcão: ");
  }

  switch (opcao)
  {
  case 1:
    adicionar();
    verificar();
  case 2:
    remover();
    verificar();
  case 3:
    listar();
    verificar();
  case 4:
    sair();

  default:
    if (opcao < 1 || opcao > 4)
    {
      printf("Opção inválida! Tente novamente.\n");
      main();
    }
  }
}