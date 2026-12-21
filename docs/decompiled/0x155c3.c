// sub_155C3 @ 0x155c3 size 0x79
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_155C3(int a1, int a2, int a3, unsigned int a4)
{
  int *v5; // eax
  int *v6; // esi
  _DWORD *v7; // edi
  int v8; // eax
  bool v9; // zf

  if ( a4 < 0x18 )
    return -2147024809;
  v5 = (int *)sub_27EF4(a4 + 24);
  v6 = v5;
  if ( v5 == nullptr )
    return -2147467259;
  v7 = v5 + 6;
  sub_27F27(v5 + 6, a3, a4);
  v6[2] = a1;
  v6[3] = a2;
  v8 = dword_5735C;
  v9 = dword_5735C == 0;
  v6[5] = (int)v7;
  v6[4] = a4;
  v6[1] = 0;
  if ( v9 )
  {
    dword_5735C = (int)v6;
    *v6 = 0;
  }
  else
  {
    while ( *(_DWORD *)(v8 + 4) != 0 )
      v8 = *(_DWORD *)(v8 + 4);
    *(_DWORD *)(v8 + 4) = v6;
    *v6 = v8;
  }
  return 0;
}

