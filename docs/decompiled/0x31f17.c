// sub_31F17 @ 0x31f17 size 0x97
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__stdcall sub_31F17(int a1, int a2, char a3, char a4)
{
  _DWORD *v4; // esi
  _DWORD *v5; // edi
  int v6; // eax
  _DWORD *v7; // ebx
  _WORD *v8; // ebx

  v4 = sub_30CC3();
  v5 = sub_30D01();
  v5[5] = 0;
  v6 = sub_30193(a1, a2);
  v7 = sub_30BA6(v6);
  v5[4] = v7;
  sub_3131F(a1, v5, (int)v7, a2);
  *((_BYTE *)v5 + 14) = 0;
  *((_BYTE *)v5 + 1) = a3;
  *((_BYTE *)v5 + 15) = 127;
  *((_BYTE *)v5 + 2) = a4;
  ++*((_WORD *)v7 + 2);
  v8 = sub_30CF3();
  *(_DWORD *)v8 = v5;
  v8[2] = 1;
  sub_30D0F(a1, (int)v4, (int)v8);
  v4[21] += 0x80000000;
  if ( sub_2FF17(a1, a2) )
    sub_31B78(a2, (int)v4, a1, (int)v8);
  return v4;
}

