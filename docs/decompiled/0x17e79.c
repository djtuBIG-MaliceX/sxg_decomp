// sub_17E79 @ 0x17e79 size 0xde
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_17E79(int a1, _DWORD *a2)
{
  int v2; // esi
  _DWORD *v4; // ebx
  int v5; // edi
  int v6; // eax
  int v7; // esi
  int v8; // esi
  int v9; // eax
  bool v10; // zf
  int v11; // [esp+4h] [ebp-Ch]
  int v12; // [esp+8h] [ebp-8h]
  int v13; // [esp+Ch] [ebp-4h]

  v2 = a1;
  if ( a1 == 0 )
    return 5;
  v4 = a2;
  a1 = *a2;
  v13 = a2[2];
  v6 = a2[3];
  a2 = (_DWORD *)a2[1];
  v5 = (int)a2;
  v12 = v6;
  sub_27D12(1);
  sub_173B3(0, 0, 1);
  v11 = sub_17BEE(v2, &a1, v5, a1);
  a1 = sub_17D57(v5, v2, a1, v13);
  sub_17D9B(v5, v2, a1);
  a1 = sub_17E12((int)a2, v2, a1, v12);
  sub_173B3(0, (int)a2, 0);
  sub_27D12(2);
  v4[4] = *(int *)((char *)&dword_6E0C0 + v2);
  v4[5] = sub_27D12(3);
  v7 = sub_17715(8);
  v8 = sub_17715(7) + v7;
  v9 = sub_17715(6);
  v10 = a1 == 0;
  *v4 = v9 + v8;
  return !v10 && v11 != 0;
}

