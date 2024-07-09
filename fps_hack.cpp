#include "pch.h"
#include "hooks.h"

/*
{ Game   : Client-Win64-Shipping.exe
  Version:
  Date   : 2024-05-24
  Author : Apinsiao

  This script does blah blah blah
}

[ENABLE]

aobscanmodule(fpslock,Client-Win64-Shipping.exe,F3 0F 10 04 9F EB) // should be unique
alloc(newmem,$1000,fpslock)

label(code)
label(return)

newmem:

code:
  mov [rdi+rbx*4],(float)144 //fps
  movss xmm0,[rdi+rbx*4]
  jmp return

fpslock:
  jmp newmem
return:
registersymbol(fpslock)

[DISABLE]

fpslock:
  db F3 0F 10 04 9F

unregistersymbol(fpslock)
dealloc(newmem)

{
// ORIGINAL CODE - INJECTION POINT: Client-Win64-Shipping.exe+44BB7A8

Client-Win64-Shipping.exe+44BB77F: EB 03                 - jmp Client-Win64-Shipping.exe+44BB784
Client-Win64-Shipping.exe+44BB781: 48 8B CB              - mov rcx,rbx
Client-Win64-Shipping.exe+44BB784: 44 0F 2F 0C 8E        - comiss xmm9,[rsi+rcx*4]
Client-Win64-Shipping.exe+44BB789: 48 8B 74 24 70        - mov rsi,[rsp+70]
Client-Win64-Shipping.exe+44BB78E: 73 1F                 - jae Client-Win64-Shipping.exe+44BB7AF
Client-Win64-Shipping.exe+44BB790: 80 3D 09 19 7D 03 00  - cmp byte ptr [Client-Win64-Shipping.exe+7C8D0A0],00
Client-Win64-Shipping.exe+44BB797: 74 0F                 - je Client-Win64-Shipping.exe+44BB7A8
Client-Win64-Shipping.exe+44BB799: FF 15 49 71 BE 01     - call qword ptr [Client-Win64-Shipping.exe+60A28E8]
Client-Win64-Shipping.exe+44BB79F: 3B 05 EB 18 7D 03     - cmp eax,[Client-Win64-Shipping.exe+7C8D090]
Client-Win64-Shipping.exe+44BB7A5: 0F 95 C3              - setne bl
// ---------- INJECTING HERE ----------
//0x04610D08 15 5560
Client-Win64-Shipping.exe+44BB7A8: F3 0F 10 04 9F        - movss xmm0,[rdi+rbx*4]
// ---------- DONE INJECTING  ----------
Client-Win64-Shipping.exe+44BB7AD: EB 03                 - jmp Client-Win64-Shipping.exe+44BB7B2
Client-Win64-Shipping.exe+44BB7AF: 0F 28 C6              - movaps xmm0,xmm6
Client-Win64-Shipping.exe+44BB7B2: 48 8B 5C 24 78        - mov rbx,[rsp+78]
Client-Win64-Shipping.exe+44BB7B7: 0F 28 74 24 50        - movaps xmm6,[rsp+50]
Client-Win64-Shipping.exe+44BB7BC: 44 0F 28 4C 24 30     - movaps xmm9,[rsp+30]
Client-Win64-Shipping.exe+44BB7C2: 48 83 C4 60           - add rsp,60
Client-Win64-Shipping.exe+44BB7C6: 5F                    - pop rdi
Client-Win64-Shipping.exe+44BB7C7: C3                    - ret
Client-Win64-Shipping.exe+44BB7C8: CC                    - int 3
Client-Win64-Shipping.exe+44BB7C9: CC                    - int 3
}
*/

/*
void load_custom_script() {
	UC::FString ScriptContent = L"\n"
		"const LogW = logger.warn;\n"
		"\n"
		"LogW(`test1234test4321`);\n";

	UC::FString ScriptPath = L"..\\..\\..\\Client\\Content\\Aki\\JavaScript\\Game\\NewWorld\\SceneItem\\test.js";
	SDK::UKuroStaticLibrary::SaveStringToFile(ScriptContent, ScriptPath, false);
	SDK::UKismetStringLibrary* lib = SDK::UKismetStringLibrary::GetDefaultObj();
	SDK::UPuertsBlueprintLibrary* puertLib = SDK::UPuertsBlueprintLibrary::GetDefaultObj();
	SDK::FName module = lib->Conv_StringToName(L"tester");
	SDK::UGameInstance* gameInstance = SDK::UWorld::GetWorld()->OwningGameInstance;
	puertLib->ExecuteModuleInSharedJsEnv(module);
}

*/

/*
* Address of signature = Client-Win64-Shipping.exe + 0x07F29F60
"\x28\xDF\x05\x00\x00\x00\x00\x00\x78", "xxx????xx"
"28 DF 05 ? ? ? ? 00 78"

Address of signature = Client-Win64-Shipping.exe + 0x07F29F60
"\x28\xDF\xC5\x0B", "xxxx"
"28 DF C5 0B"
*/

/*
{ Game   : Client-Win64-Shipping.exe
  Version:
  Date   : 2024-05-24
  Author : Apinsiao

  This script does blah blah blah
}

[ENABLE]

aobscanmodule(timedilation,Client-Win64-Shipping.exe,2E 48 85 DB 74 0A F3 0F 10 8B D8 00 00 00) // should be unique
alloc(newmem,$1000,timedilation)

label(code)
label(return)

newmem:
  cmp [rbx+48],#1
  jne @f
  mov [rbx+D8],(float)2 //1 is normal speed
code:
  movss xmm1,[rbx+000000D8]
  jmp return

timedilation+06:
  jmp newmem
  nop 3
return:
registersymbol(timedilation)

[DISABLE]

timedilation+06:
  db F3 0F 10 8B D8 00 00 00

unregistersymbol(timedilation)
dealloc(newmem)

{
// ORIGINAL CODE - INJECTION POINT: Client-Win64-Shipping.exe+3E98577

Client-Win64-Shipping.exe+3E9855B: 75 15                    - jne Client-Win64-Shipping.exe+3E98572
Client-Win64-Shipping.exe+3E9855D: 48 85 DB                 - test rbx,rbx
Client-Win64-Shipping.exe+3E98560: 74 3E                    - je Client-Win64-Shipping.exe+3E985A0
Client-Win64-Shipping.exe+3E98562: 48 8B 03                 - mov rax,[rbx]
Client-Win64-Shipping.exe+3E98565: 48 8B CB                 - mov rcx,rbx
Client-Win64-Shipping.exe+3E98568: FF 90 E8 04 00 00        - call qword ptr [rax+000004E8]
Client-Win64-Shipping.exe+3E9856E: 84 C0                    - test al,al
Client-Win64-Shipping.exe+3E98570: 74 2E                    - je Client-Win64-Shipping.exe+3E985A0
Client-Win64-Shipping.exe+3E98572: 48 85 DB                 - test rbx,rbx
Client-Win64-Shipping.exe+3E98575: 74 0A                    - je Client-Win64-Shipping.exe+3E98581
// ---------- INJECTING HERE ----------
Client-Win64-Shipping.exe+3E98577: F3 0F 10 8B D8 00 00 00  - movss xmm1,[rbx+000000D8]
// ---------- DONE INJECTING  ----------
Client-Win64-Shipping.exe+3E9857F: EB 08                    - jmp Client-Win64-Shipping.exe+3E98589
Client-Win64-Shipping.exe+3E98581: F3 0F 10 0D CF 08 25 02  - movss xmm1,[Client-Win64-Shipping.exe+60E8E58]
Client-Win64-Shipping.exe+3E98589: 48 8B 4F 28              - mov rcx,[rdi+28]
Client-Win64-Shipping.exe+3E9858D: 4C 8B CF                 - mov r9,rdi
Client-Win64-Shipping.exe+3E98590: F3 0F 59 CE              - mulss xmm1,xmm6
Client-Win64-Shipping.exe+3E98594: 44 8B C6                 - mov r8d,esi
Client-Win64-Shipping.exe+3E98597: 48 8B 01                 - mov rax,[rcx]
Client-Win64-Shipping.exe+3E9859A: FF 90 78 03 00 00        - call qword ptr [rax+00000378]
Client-Win64-Shipping.exe+3E985A0: 48 8B 5C 24 40           - mov rbx,[rsp+40]
Client-Win64-Shipping.exe+3E985A5: 48 8B 6C 24 48           - mov rbp,[rsp+48]
}
*/