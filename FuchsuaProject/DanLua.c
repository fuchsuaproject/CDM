#include"v.h"
#pragma pack(push,1)

#define DanLuaC "0.5"

char* tknptr = NULL;
int Field = 0;
int Giphi = 0;
int isPostThen = 0;

#define F_GOTO 19

void cdm_DanLua_Token_IF(char** argp) {
	//
	Field = 2; // 필드: if
	return;
}

void cdm_DanLua_Token_LOCAL(char** argp) {
	Field = 1; // 필드: local
	return;
}

void cdm_DanLua_Token_WHILE(char** argp) {
	Field = 3;
	return;
}

void cdm_DanLua_Token_FOR(char** argp) {
	Field = 4;
	return;
}

void cdm_DanLua_Token_END(char** argp) {
	Field = 5;
	Giphi--;
	return;
}

typedef struct {
	void (*func)(char** argp);
	char* name;
}if_table_t;

if_table_t ift[] = {
	{NULL, NULL},
};

typedef struct {
	char name[32];
	unsigned char* ptr;
	int type;
	int reserved1;
	long long reserved2[2];
}symbol_t;

typedef union {
	unsigned char* nil;
	long long number;
	unsigned char* string;
	long long boolean;
	unsigned char* table;
	unsigned char* function;
	unsigned char* userdata;
	unsigned char* thread;
}DType;

//__cdecl(alignas(1)) h
typedef struct {
	int type;
	DType* value;
}DValue;

DValue*(*DFunctionExemple)(int,DValue*);

// .code .symbol .heap .local .stack .str .const 순서 바이너리 파일

typedef struct {
	unsigned long long size;
	unsigned char*     prev;
	unsigned char*     next;
}DHeapBlock;

typedef struct {
	int key_type;
	DType* key_value;
	int value_type;
	DType* value_value;
	void* thisl;
}DKeyV;

typedef struct {
	DKeyV* dict_arr;
	DValue* numkey_arr;
	int size;
	int rea;
	void* metatable;
}table_t;

#define CRRMCHN 8192

int exit_list_head = 0;
int false_list_head = 0;
int loop_start_head = 0;
int loop_end_head = 0;
int data_section_head = 0;
char machine_code[CRRMCHN];
int current_state[65536];
int state_stack_address = 0;
int current_index_address = 0;
#define STATE_VIEW current_state[state_stack_address]
#define STATE_PUSH(x) state_stack_address++;STATE_VIEW=x;;
symbol_t static_symbol[256];
#define $ ;
#define rshrsh rshptr[*crrstr+temp_count]
#define ccc1(x) *(rshptr + *crrstr + x)
#define ccc2 char* temp_str = realloc(NULL, sizeof(char) * temp_count + 1);\
strncpy_s(temp_str, temp_count+1, &rshptr[*crrstr], temp_count);\
*crrstr = *crrstr + temp_count;\
temp_count = 0;\
return temp_str;
#define ccc3(x) *(rshptr+*crrstr) == x
#define ccc31(x,y) strncmp(rshptr+*crrstr,x,y)==0
char* NextToken(int* crrstr, char* rshptr) { // feak
	int temp_count = 0;
	while (1) {
		if (ccc1(0) == 0) {
			return NULL;
		}
		if (ccc1(0) == ' ' || ccc1(0) == '\n' || ccc1(0) == '\t') {
			(*crrstr)++;
			continue;
		}
		if (ccc1(0) == '_' || isalpha(ccc1(0))) {
			if (ccc1(temp_count) == '_' || isalnum(ccc1(temp_count))) {
				temp_count++;
				continue;
			}
			else {
				//temp_count++;
				ccc2;
			}
		}
		if (strncmp(rshptr+*crrstr, "0x", 2) == 0) {
			if (temp_count <= 1) { temp_count += 2; continue; }
			if (isxdigit(rshrsh)) {
				temp_count++;
				continue;
			}
			else {
				//temp_count++;
				ccc2;
			}
		}
		if (strncmp(&ccc1(0), "0b", 2) == 0) {
			if (temp_count <= 1) { temp_count += 2; continue; }
			if (rshrsh == '1' || rshrsh == '0') {
				temp_count++;
				continue;
			}
			else {
				//temp_count++;
				ccc2;
			}
		}
		if (isdigit(ccc1(0))) {
			if (isdigit(rshrsh)) {
				temp_count++;
				continue;
			}
			else {
				//temp_count++;
				ccc2;
			}
		}
		if (ccc3('+') || ccc3('-') || ccc3(';')) {
			temp_count++;
			ccc2;
		}
		else if (ccc31("==", 2)||ccc31("~=",2)) {
			temp_count += 2;
			ccc2;
		}
		else {
			temp_count++;
			ccc2;
		}
	}
}

void cdm_TokeningTest(char** argp) {
	int count = 0;
	char* utst = "0x0 hello123 666aaa _0x abc+def==0 0-0";
	char* ipip = NextToken(&count, utst);
	printf("%s;", ipip);
	while (ipip != NULL) {
		ipip = NextToken(&count, utst);
		printf("%s;", ipip);
		free(ipip);
	}
	count = 0;
	ipip = NextToken(&count, "655");
	int ddd = toDigit(ipip);
	free(ipip);
	printf("\n%d\n", ddd);
	system("pause");
}

void cdm_DanLua_IfState(char** argp) {
	
}

void cdm_DanLua_NoneState(char** argp) {
	
}
typedef char basicStr;
basicStr* Compile_InFile = NULL;
basicStr* Compile_OutFile = NULL;
int toMode = 0;
#define MODE_PE 0
#define MODE_LET 1
void cdm_DanLuaMain_InFileName(char** argp, int a) {
	int lenarg = strlen(argp[a + 1]);
	Compile_InFile = (basicStr*)malloc(sizeof(basicStr*)*lenarg);
	strncpy(Compile_InFile, argp[a+1], lenarg+1);//IJ UJI IJU IUJ JUI
	//return 0;
}
void cdm_DanLuaMain_OutFileName(char** argp, int a) {
	int lenarg = strlen(argp[a + 1]);
	Compile_OutFile = (basicStr*)malloc(sizeof(basicStr*) * lenarg);
	strncpy(Compile_OutFile, argp[a + 1], lenarg+1);//IJ UJI IJU IUJ JUI
	//return 0;
}

#define cdm_DanLua_ToDigit toDigit
void cdm_DanLuaMain_SetMode(char** argp, int a) {
	int b = cdm_DanLua_ToDigit(argp[a + 1]);
	//return 0;
}

int toDigit(char* a) {
	int b = 0; // TODO: 여기 구현
	int c = 0;
	int d = 0;
	int e = 0;
	int f = 0;
	int g = 0;
	while (1) {
		if (!isdigit(a[b])) {
			break;
		}
		b++;
		//}
	}
	while (c!=b) {
		//mttw2221
		if (isdigit(a[c])) {
			// TODO: 10진법 시프트
			d = d * 10 + (a[c] - '0');
		}
		c++;
	}
	return d;
}

typedef struct cdm_If_Struct_DanLuaMain {
	void (*FunctionPointer)(char** argp, int a);
	char* string;
}cdm_If_Struct_DanLuaMain_t;

cdm_If_Struct_DanLuaMain_t cdm_If_DanLuaMain[] = {
	{cdm_DanLuaMain_InFileName, "input"},
	{cdm_DanLuaMain_OutFileName, "output"},
	{cdm_DanLuaMain_SetMode, "mode"},
	{NULL, NULL}
};



void cdm_DanLuaMain(char** argp) {
	//int i = 0;
	// 변수 선언
	int count1 = 0;
	// while문1703640
	while (argp[count1] != NULL) {
		printf("argp[%d]=%s\n", count1, argp[count1]);
		count1++;
	}
	count1 = 0;
	int count2 = 0;
	//luke1028
	for (count2 = 2; argp[count2] && argp[count2 + 1]; count2 = count2 + 2) {
		count1 = 0;
		while (cdm_If_DanLuaMain[count1].string && strcmp(argp[count2], cdm_If_DanLuaMain[count1].string) != 0) count1++;
		if (cdm_If_DanLuaMain[count1].string) cdm_If_DanLuaMain[count1].FunctionPointer(argp, count2);
	}
	printf("<QML><SetInfo input=\"%s\" output=\"%s\" /></QML>", Compile_InFile, Compile_OutFile);
	system("pause");
}

// CDM 0.0.6 마일스톤 1 DanLua(Seleneal) 토큰 분리 기능 + 기본 쉘 (0.0.6.0.13)
// CDM 0.0.6 마일스톤 2 DanLua(Seleneal) 코드 생성 기능