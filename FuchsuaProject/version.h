#pragma once
#define CDMVersion "0.0.6"
#define CDMBuild "0.15"

//tar -cvf "$(SolutionDir)t\CDM.zip" -C "$(OutDir)" .

#define o
/*
NextToken 함수를 개편할 때를 포함하여 본 작업을 하기 전 작업인 쉘 작업에서 삽입한
디버그 동작을 디버그 동작으로 인식하지 못하여 한동안 제거하지 못 하였으나 드디어
발견하였다.

CDM 0.0.6.0 목표
마일스톤 1: 쉘 작업 완성 0.0.6.0.12
마일스톤 2: 1차 렉서 완성 0.0.6.0.13
마일스톤 3: 렉서 개편 0.0.6.0.14
마일스톤 4: 기계어
마일스톤 5: DanLua와 shell과 연결
*/

//행 28:29, (없음)