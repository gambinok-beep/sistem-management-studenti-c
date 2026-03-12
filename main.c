#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

typedef struct {
	int nr_matricol;
	char nume[50];
	float medie;
}Student;

void adaugaStudent(Student lista[], int* nr_studenti)
{
	Student s;
	printf("Introdu numarul matricol al studentului: ");
	scanf("%d", &s.nr_matricol);
	printf("Introdu numele: ");
	while (getchar() != '\n');
	fgets(s.nume, sizeof(s.nume), stdin);
	s.nume[strlen(s.nume) - 1] = '\0';
	printf("Introdu media: ");
	scanf("%f", &s.medie);
	lista[*nr_studenti] = s;
	(*nr_studenti)++;
}

void afiseazaStudenti(Student lista[], int numarstudenti) {
	if (numarstudenti == 0) {
		printf("\nNu exista studenti adaugati momentan.\n");
		return;
	}

	printf("\n============== LISTA STUDENTI ==============\n");
	for (int i = 0; i < numarstudenti; i++) {
		printf("ID: %-4d | Nume: %-20s | Medie: %.2f\n",
			lista[i].nr_matricol, lista[i].nume, lista[i].medie);
	}
	printf("============================================\n");
}

void writefile(Student lista[], int nr_studenti)
{
	FILE* fisier = fopen("studenti.txt", "w");
	if (fisier == NULL) {
		printf("Nu se poate deschide fisierul");
	}
	for (int i = 0; i < nr_studenti; i++)
	{
		fprintf(fisier, "%d\n%s\n%.2f\n", lista[i].nr_matricol, lista[i].nume, lista[i].medie);
	}
	fclose(fisier);
}

int main()
{
	Student listaStudenti[100];
	int nr_studenti = 0;
	int optiune;
	do {
		printf("\n--- Sistem Management Studenti ---\n");
		printf("1. Adauga student\n");
		printf("2. Afiseaza toti studentii\n");
		printf("0. Creeaza fisierul, salveaza si Iesi\n");
		printf("Alege o optiune: ");
		scanf("%d", &optiune);

		switch (optiune) {
		case 1:
			adaugaStudent(listaStudenti, &nr_studenti);
			break;
		case 2:
			afiseazaStudenti(listaStudenti, nr_studenti);
			break;
		case 0:
			writefile(listaStudenti, nr_studenti);
			break;
		}
	} while (optiune != 0);

	return 0;

}
