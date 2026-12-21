// sub_30BD6 @ 0x30bd6 size 0xac
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30BD6(int **a1, int a2)
{
  int v3; // ebx
  int *v4; // eax
  int *v5; // esi
  int v6; // eax
  int v7; // eax
  int v9; // [esp+18h] [ebp+Ch]

  v9 = sub_2FBAB(a2);
  v3 = sub_2FBB5(a2);
  v4 = (int *)sub_27EF4((void *)0x28);
  ++dword_E8B20;
  v5 = v4;
  v4[8] = 0;
  v4[9] = dword_E8B24;
  if ( dword_E8B24 != 0 )
    *(_DWORD *)(dword_E8B24 + 32) = v4;
  dword_E8B24 = (int)v4;
  v6 = sub_2FBCA(a2);
  v7 = sub_15E97(v6, v3);
  *((_WORD *)v5 + 2) = 0;
  *v5 = v9;
  v5[2] = v7;
  v5[3] = v3;
  *((_WORD *)v5 + 8) = sub_2FBE0(a2);
  *((_WORD *)v5 + 9) = sub_2FBEF(a2);
  v5[5] = sub_2FBFE(a2);
  v5[6] = sub_2FC0C(a2);
  *((_WORD *)v5 + 14) = sub_2FC1A(a2);
  *((_WORD *)v5 + 15) = sub_2FC29(a2);
  *a1 = v5;
  return 0;
}

