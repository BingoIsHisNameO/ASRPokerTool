# include <stdio.h>
# include <windows.h>
# include <stdlib.h>
# include <string.h>
# include <tchar.h>
# include <windows.h>


void print_from_file(const char* filename) {
	FILE* file = fopen(filename, "r");
	if (!file) return;

	char buffer[256];
	while (fgets(buffer, sizeof(buffer), file)) {
		printf("%s", buffer);
	}
	fclose(file);
}


void createProcess() {

	STARTUPINFOW si = { 0 };
	PROCESS_INFORMATION pi = { 0 };
	int optionP = 0;
	int priorityOption = 0;
	char areYouSure[] = "";
	DWORD PriorityChoice = BELOW_NORMAL_PRIORITY_CLASS;
	TCHAR exeChoice[256];
	TCHAR fullPath[256];
	DWORD realtime = REALTIME_PRIORITY_CLASS;
	DWORD high = HIGH_PRIORITY_CLASS;
	DWORD aboveNormal = ABOVE_NORMAL_PRIORITY_CLASS;
	DWORD normal = NORMAL_PRIORITY_CLASS;
	DWORD belowNormal = BELOW_NORMAL_PRIORITY_CLASS;
	DWORD idle = IDLE_PRIORITY_CLASS;
	si.cb = sizeof(si);


	printf("The process created by ASRPoker have BELOW_NORMAL_PRIORITY_CLASS unless specified. \n");
	printf("Select what option you would like:\n");
	printf("1. Create an EXE of your choice:\n");
	printf("2. Configure PRIORITY_CLASS\n");
	printf("3. Back to Menu\n");
	scanf_s("%d", &optionP);

	if (optionP == 1) {

		printf("Which EXE? (Default Search Location = System32)\n");
		_tscanf_s(_T("%255s"), exeChoice, (unsigned)_countof(exeChoice));
		_stprintf_s(fullPath, _countof(fullPath), _T("C:\\Windows\\System32\\%s"), exeChoice);
		_tprintf(_T("You chose: %s\n"), fullPath);


		if (!CreateProcessW(

			fullPath,
			NULL,
			NULL,
			NULL,
			FALSE,
			PriorityChoice,
			NULL,
			NULL,
			&si,
			&pi
		)) {
			printf("(-) failed to create process: %ld\n", GetLastError());
			createProcess();
		}
		printf("(+) process started! pid: %ld\n", pi.dwProcessId);
		createProcess();
		WaitForSingleObject(pi.hProcess, INFINITE);

		CloseHandle(pi.hProcess);
		CloseHandle(pi.hThread);

	}

	if (optionP == 2) {

		printf("WARNING! Setting your priotity above BELOW_NORMAL_PRIORITY_CLASS may cause issues with your computer as the defined process will superceed critical Windows processes.\n");
		printf("Options:\n");
		printf("0 = Realtime (DANGEROUS)\n");
		printf("1 = High (RISKY)\n");
		printf("2 = Above Normal (Medium Risk)\n");
		printf("3 = Normal\n");
		printf("4 = Below Normal\n");
		printf("5 = Idle\n");
		printf("Your choice?\n");
		scanf_s("%d", &priorityOption);
		printf("You selected %d!\n", priorityOption);



		switch (priorityOption) {

		case 0:
			PriorityChoice = REALTIME_PRIORITY_CLASS;
			printf("Selected Realtime (DANGEROUS)\n");
			break;

		case 1:
			printf("Selected High (RISKY)\n");
			PriorityChoice = HIGH_PRIORITY_CLASS;
			break;

		case 2:
			printf("Selected Above Normal (Medium Risk)\n");
			PriorityChoice = ABOVE_NORMAL_PRIORITY_CLASS;
			break;

		case 3:
			printf("Selected Normal\n");
			PriorityChoice = NORMAL_PRIORITY_CLASS;
			break;

		case 4:
			printf("Selected Below Normal\n");
			PriorityChoice = BELOW_NORMAL_PRIORITY_CLASS;
			break;

		case 5:
			printf("Selected Idle\n");
			PriorityChoice = IDLE_PRIORITY_CLASS;
			break;


		}

		printf("Your priority choice is now: %lu\n", PriorityChoice);
		createProcess();

	}

	if (optionP == 3) {

		main();

	}




}

int main(void) {

	print_from_file("asciiart.txt");
	printf("\n");
	printf("\n");
	printf("\nWelcome to ASRPoker!\n");
	printf("\nTime to poke your rules...\n");
	printf("\nFULL DISCLOSURE: This application is intended to be used for ASR Rule testing, SIEM / SOAR Detection Rule testing and generally trying to set off alerts for the point of fixing and tweaking them. Do not use them against systems you do not own, or do not have permission to test.\n");
	printf("\n");

	int option = 0;
	printf("Which type of rule would you like to test?\n");
	printf("1. Creating Processes through Win32 API (Selectable Process)\n");
	printf("2. Creating Child Processes through Win32 API (Selectable Parent and Child)\n");
	printf("\n");
	scanf_s("%d", &option);
	printf("\n");
	printf("You selected %d!\n", option);

	switch (option) {

	case 1:
		createProcess();
		break;

	case 2:
		break;

	case 3:
		break;

	case 4:

		break;


	}

}



