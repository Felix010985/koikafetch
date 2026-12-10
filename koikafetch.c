/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Университет Масикса (Санкт Петербург) имени Маи Койки
 */
#include <stdio.h>
#include <string.h>
#include "memory.h"
#include "etc.h"

void printmaya() {
	FILE *f = fopen("mayakoika.six", "r");
	if (f) {
		/* построчно читаем six файл
		 * так как терминал понимает сразу поток то даже не надо преобразовать в массив и подключать в виде заголовка.
		 * достаточно просто иметь six файл рядом с бинарем чтобы его читать сразу, ну либо тут захардкодить путь можно в принципе тоже.
		 */
		char ch;
		while((ch = fgetc(f)) != EOF) {
			putchar(ch);
		}
		fclose(f);
	}
}

int main() {
	/* сначала короче принтим Маю */
	printmaya();
	FILE *f = fopen("/etc/os-release", "r");
	if (f == NULL) {
		/* если файла не существует то пишем какую то хуйню хз */
		printf("Oops erroring\n");
		return 1;
	}

	char line[256];
	char pretty_name[256] = "MayakoikaOS";
	const char *prefix = "PRETTY_NAME=";
	size_t prefix_len = strlen(prefix);

	while (fgets(line, sizeof(line), f) != NULL) {
		/* читаем файл, если не находим pretty_name то будет MayakoikaOS */
		if (strncmp(line, prefix, prefix_len) == 0) {
			line[strcspn(line, "\r\n")] = '\0';

			char *value = line + prefix_len;
			size_t len = strlen(value);

			if (len >= 2 && value[0] == '"' && value[len - 1] == '"') {
				value[len - 1] = '\0';
				value++;
			}

			strncpy(pretty_name, value, sizeof(pretty_name) - 1);
			pretty_name[sizeof(pretty_name) - 1] = '\0';
			break;
		}
	}
	fclose(f);
	/* обязательно тут курсор переставить вправо чтобы начать рисовать текст справа */
	const char *user = getuser();
	const char *host = gethost();
	printf("\033[12A\033[26C\033[35m%s\033[0m@\033[35m%s\033[0m\n", user, host);
	printf("\033[26C---------------------\n");
	printf("\033[26C\033[35mOS\033[0m: %s\n", pretty_name);
	kernel();
	printf("\033[26C\033[35mUptime\033[0m: 14 hours, 88 mins\n");
	shell();
	printf("\033[26C\033[35mDE\033[0m: Mayakoika ENV (X11)\n");
	printf("\033[26C\033[35mWM\033[0m: Mayu (X11)\n");
	printf("\033[26C\033[35mTerminal\033[0m: Koikterm\n");
	printf("\033[26C\033[35mCPU\033[0m: GenuineMayakoika i1-488MK x88-64\n");
	printf("\033[26C\033[35mGPU\033[0m: Maya WWVMPipe OpenMAYAKOIKA\n");
	printmemory();

	printf("\033[26C\033[40m   \033[41m   \033[42m   \033[43m   \033[44m   \033[45m   \033[46m   \033[47m   \033[0m\n");
	printf("\033[26C\033[100m   \033[101m   \033[102m   \033[103m   \033[104m   \033[105m   \033[106m   \033[107m   \033[0m\n");

	return 0;
}
