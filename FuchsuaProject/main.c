/*
#######################################
# 레몬코림 소개 #                     #
#######################################
# Link: https://discord.gg/zVmzkd47HA #
#######################################
*/

/*
CDM Q 분기 안내

CDM에서 Q 분기는 오래된 분기 중 하나입니다. 현재는 DanLua 컴파일러 제작에 쓰이고 있습니다.
*/

// CDM Main Source File
// 이 줄에서부터는 기여자를 위한 기본 동작 원리 주석 설명입니다.

// 기능들
// CDM은 커맨드 라인 인터페이스 셸, NKB라는 함수형 프로그래밍 언어를 위한 컴파일러,
// 그리고 Q라는 4비트 그래픽 라이브러리를 포함합니다.(Q는 타 프로젝트로 분리 예정)

// CDM 메인 동작 원리


// 셸 모드
// CDM은 기본적으로 커맨드 라인 셸 모드로 동작합니다.
// 사용자는 CDM 셸에서 다양한 명령어를 입력하여 파일 시스템을 탐색하고,
// 디렉토리를 변경하며, 파일 및 디렉토리를 생성하거나 삭제할 수 있습니다.

// DanLua 컴파일러 모드
// CDM 내부에는 C로 구현된 DanLua 컴파일러가 내장되어 있습니다.
// DanLua는 C 같은 시스템 프로그래밍 언어입니다.

// CDM은 이러한 기능들을 통합하여 사용자가 다양한 작업을 수행할 수 있도록 지원합니다.

// 여기 부터는 메인소스코드
#include"v.h"
//#define q_io 0
#include"binary.h"

char cdm_OpsionInput[9][260] = { 0, };
char* cdm_StringPointer;
int main_Start = 0;

char* option;

extern char cdm_HyeonjaeDirectoryGyeongro[260];

//

struct cdm_Link {
	void* functionPointer;
	char* optionString;
};

void cdm_TokenTest(char** argp) {
	for (int i = 0; argp[i] != NULL; i++) {
		//printf("argp[%d]: %s\n", i, argp[i]);
	}
}

static inline char* cdm_Token1(char* input, char* delimiter, char* exept, int i, int* isExept) {
	if (exept != NULL && input[i] == exept[0]) {
		(*isExept)++;
		return NULL;
	}
	input[i] = '\0';
	return &input[i + 1];
}
static inline void cdm_Token2(int parasolmiter, int* isExept) {
	if (parasolmiter) {
		(*isExept)--;
	}
}

//char
char* sebo = NULL;
int isExept = 0;

char* cdm_TokenInString(char* input, char* delimiter, char* exept) {
	volatile char* dinput = NULL;
	int DirectCall = 0;
	for (int i = 0; input != NULL && input[i] != '\0'; i++) {
		printf("p\n");
		if (isExept == 0 && input[i] == delimiter[0]) {
			sebo = cdm_Token1(input, delimiter, exept, i, &isExept);
			if (sebo != NULL) {
				return input;
			}
		}
		else if (isExept) {
			cdm_Token2(exept[0] == input[i], &isExept);
		}
		dinput = input;
	}
	char* domi = sebo;
	for (int j = 0; input == NULL && sebo != NULL && sebo[j] != '\0'; j++) {
		if (DirectCall == 1) {
			sebo = NULL;
			break;
		}
		printf("pa\n");
		if (isExept == 0 && sebo[j] == delimiter[0]) {
			sebo = cdm_Token1(sebo, delimiter, exept, j, &isExept);
			if (sebo != NULL) {
				return domi;
			}
		}
		else if (isExept) {
			cdm_Token2(exept[0] == sebo[j], &isExept);
		}
		if (sebo[j + 2] == '\0') {
			dinput = sebo;
			//sebo = NULL;
			DirectCall = 1;
		}
		dinput = sebo;
	}
	if(input == NULL) {
		sebo = NULL;
	}
	//volatile __asm("sub rax 4");
	return dinput;
}

char** cdm_OptionToken(char* input) {
	char* token = cdm_TokenInString(input, " ", "\"");
	int tokenLen = 0;
	char** argp = NULL;
	int count = 0;
	int isDDaomPyo = 0;
	while (token != NULL) {
		printf("jjj\n");
		if (0 && token[0] == '\"') {
			isDDaomPyo = 1;
			token++;
			//조치
			
		}
		if (isDDaomPyo == 1) {
			// 아래 것 무시하고 짜면은;
			char* eee = NULL;
			////cdm_eee(token, eee);
			/*char* l0 = strchr(token, '\"');
			if (l0 != NULL){
				l0[0] = '\0';
			}*/
			//char* newToken = strtok(NULL, "\"");
			tokenLen = strlen(token);
			argp = realloc(argp, sizeof(char*) * (count + 1));
			argp[count] = malloc(tokenLen + 1);
			strcpy(argp[count], token);
			//token = newToken;
			token = cdm_TokenInString(NULL, " ", "\"");
			count++;
			isDDaomPyo = 0;
			continue;
		}
		//아래 코드를 realloc 으로 할 예정
		tokenLen = strlen(token);
		argp = realloc(argp, sizeof(char*) * (count + 1));
		argp[count] = malloc(tokenLen + 1);
		strcpy(argp[count], token);
		token = cdm_TokenInString(NULL, " ", "\"");
		count++;
	}
	argp = realloc(argp, sizeof(char*) * (count + 1));
	argp[count] = NULL;
	return argp;
}

void cdm_Free2DArray(char** array, int size) {
	for (int i = 0; i < size; i++) {
		free(array[i]);
	}
	free(array);
}

int cdm_Ln_Bomb(char* LnStr) {
	//QZ
	int i = 0;
	while (LnStr[i] != '\n') { i++; }
	LnStr[i] = 0;
	return 0;
}

struct cdm_Link cdm_LinkList[] = { {cdm_ShellMainCode, "shell"}, {cdm_TokeningTest, "utst"}, {cdm_DanLuaMain, "danlua"}, { NULL, NULL }};
static inline void cdm_Arg1(char** argp);
static inline void cdm_Arg0() {
	char** argp = NULL;
	// 옵션이 없는 경우 자주쉘 모드로 갑니다.
	// 보안상 리유로 scanf를 사용하지 않고 fgets나 scanf_s를 련락합니다.
	char* input = (char*)malloc(260);
	fgets(input, 260, stdin);
	cdm_Ln_Bomb(input);
	if(input != NULL) {
		argp = cdm_OptionToken(input);
	}
	cdm_Arg1(argp);
	free(input);
	//return;
}

static inline void cdm_Arg1(char** argp) {
	// 만약 옵션이 있다면 cdm_LinkList를 돌려서 해당 옵션을 찾습니다.
	int found = 0;
	for (int i = 0; cdm_LinkList[i].optionString != NULL; i++) {
		if (strcmp(argp[1], cdm_LinkList[i].optionString) == 0) {
			void (*func)(char** argp) = cdm_LinkList[i].functionPointer;
			// printf("%s %s\n", argp[1], cdm_LinkList[i].optionString);
			func(argp);
			found++;
			break;
		}
	}
	if (found == 0) {
		printf("Not found option\nError: CDM could not find option that you entered.\n");
		//return;
	}
	//
}

int main(int argc, char* argv[]) {
	// 1. argv[1]을 반복문으로 돌려서 if문으로 옵션을 찾습니다.
	// 2. 맞는 옵션이 있으면 cdm_LinkList[해당].functionPointer를 련락합니다.
	// 3. 맞는 옵션이 없으면 자살합니다.

	while (1) {
		if (argc > 1) {
			cdm_Arg1(argv);
		}
		else {
			cdm_Arg0();
		}
		break;
	}
	exit:
	return 0;
}