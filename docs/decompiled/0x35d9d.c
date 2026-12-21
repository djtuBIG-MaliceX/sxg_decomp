// sub_35D9D @ 0x35d9d size 0xa1
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_35D9D(int a1, __int16 a2)
{
  __int16 v2; // bx
  int v4; // esi
  int v5; // eax
  char v6; // cl
  unsigned __int8 v7; // al
  __int16 v8; // ax
  __int16 v9; // bx
  int v11; // [esp+14h] [ebp+8h]

  v2 = a2;
  v4 = *(_DWORD *)(a1 + 36);
  if ( a2 > 4095 )
    v2 = 4095;
  LOWORD(v5) = sub_343C3(*(_DWORD *)(a1 + 36));
  v11 = v5;
  if ( *(_BYTE *)(a1 + 3) == 0 )
  {
    v6 = *(_BYTE *)(v4 + 77);
    if ( v6 != 64 )
    {
      v7 = *(_BYTE *)(a1 + 4) - 36;
      if ( v7 <= 0x3Du )
      {
        v8 = *(unsigned __int8 *)((char)v7 + v4 + 112);
        if ( v8 != 0 )
          v11 += (__int16)(v8 * (v6 - 64)) / 4;
      }
    }
  }
  v9 = v11 + 2 * *(unsigned __int8 *)(a1 + 103) + v2;
  if ( v9 <= 2048 )
    v9 = 1;
  if ( v9 > 4095 )
    v9 = 4095;
  word_F45B4 = v9 & 0x7FF;
  return sub_35AB7(a1, v11, v9);
}

