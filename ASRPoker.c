# include <stdio.h>
# include <windows.h>
# include <stdlib.h>
# include <string.h>
# include <tchar.h>
# include <windows.h>
# include <processthreadsapi.h>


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

		BOOL createProcessResult;

		createProcessResult = CreateProcessW(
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
		);

		if (createProcessResult == FALSE) {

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


void createChildProcess() {

	const char* k = "[+]";
	const char* e = "[-]";
	const char* i = "[*]";
	DWORD PID = 12368;
	HANDLE hProcess;
	LPCSTR childProcess = "C:\\Windows\\System32\\notepad.exe";
	STARTUPINFOEXA si = { 0 };
	PROCESS_INFORMATION pi = { 0 };
	SIZE_T attributeSize = 0;
	LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList = NULL;
	

	printf("Type in process ID of parent you would like: ");
	scanf_s("%lu", &PID);

	printf("User entered PID: %lu\n", PID);

	DWORD currentPID = GetCurrentProcessId();
	printf("Current PID: %lu\n", currentPID);


	printf("What do you want the child process to be? (Please write in the full path with two slashes i.e C:\\\\Windows\\\\System32\\\\notepad.exe)\n");
	scanf_s("%s", &childProcess);

	printf("%s You entered: ", childProcess);

	printf("Creating Handle...\n");

	hProcess = OpenProcess(
		PROCESS_ALL_ACCESS,
		FALSE,
		PID
	);

	if (hProcess == NULL) {

		printf("%s couldn't get a handle to the process (%ld), error: %ld", e, PID, GetLastError());
		return;

	}

	printf("%s got a handle to the process!\n\\---0x%p\n", k, hProcess);


	printf("Populating Thread Attribute List...\n");

	InitializeProcThreadAttributeList(
		NULL,
		1,
		0,
		&attributeSize
	);
	DWORD error = GetLastError();

	if (error != ERROR_INSUFFICIENT_BUFFER) {

		printf("%s Unexpected sizing error: %lu\n", e, (unsigned long)error);
		return;
	}

	printf_s("Windows requires %zu bytes for the attribute list.\n", attributeSize);

	printf("Allocating memory...");

	lpAttributeList = HeapAlloc(
		GetProcessHeap(),
		0,
		attributeSize
	);

	if (lpAttributeList == NULL)
	{
		printf("%s Failed to allocate the attribute-list buffer.\n", e);
		return;
	}

	printf("Initialising attribute list with allocated memory...\n");

	BOOL initialisationResult;

	initialisationResult = InitializeProcThreadAttributeList(
		lpAttributeList,
		1,
		0,
		&attributeSize
	);

	if (initialisationResult == FALSE) {

		DWORD initialisationError = GetLastError();
		printf("%s Attribute List initialisation failed, error: %lu\n", e, (unsigned long)initialisationError);
		HeapFree(GetProcessHeap(), 0, lpAttributeList);
		lpAttributeList = NULL;
		return;
	}

	printf("%s Attribute list initialized successfully.\n", k);



	BOOL updateResult;

	printf("Updating Thread Attributes...\n");

	updateResult = UpdateProcThreadAttribute(
		lpAttributeList,
		0,
		PROC_THREAD_ATTRIBUTE_PARENT_PROCESS,
		&hProcess,
		sizeof(HANDLE),
		NULL,
		NULL
	);
	if (updateResult == FALSE) {

		// If false, cleanup required.
		DWORD updateError = GetLastError();
		printf("%s Update wasn't applied, error: %lu\n", e, (unsigned long)updateError);
		DeleteProcThreadAttributeList(lpAttributeList);
		HeapFree(GetProcessHeap(), 0, lpAttributeList);
		lpAttributeList = NULL;
		CloseHandle(hProcess);
		hProcess = NULL;
		return;
	}




	si.StartupInfo.cb = sizeof(STARTUPINFOEXA);
	si.lpAttributeList = lpAttributeList;

	printf("Creating process...");

	BOOL processCreationResult;

	processCreationResult = CreateProcessA(
		childProcess,
		NULL,
		NULL,
		NULL,
		FALSE,
		EXTENDED_STARTUPINFO_PRESENT,
		NULL,
		NULL,
		&si.StartupInfo,
		&pi
	);

	if (processCreationResult == FALSE) {

		DWORD creationError = GetLastError();
		printf("%s Creating child process has errored with %lu error code!\n", e, creationError);
		DeleteProcThreadAttributeList(lpAttributeList);
		HeapFree(GetProcessHeap(), 0, lpAttributeList);
		lpAttributeList = NULL;
		CloseHandle(hProcess);
		hProcess = NULL;
		return;
	}

	main();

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
	printf("2. Creating Child Processes through Win32 API / Spoof Parent (Selectable Parent and Child)\n");
	printf("\n");
	scanf_s("%d", &option);
	printf("\n");
	printf("You selected %d!\n", option);

	switch (option) {

	case 1:
		createProcess();
		break;

	case 2:
		createChildProcess();
		break;

	case 3:
		break;

	case 4:

		break;


	}

} 



