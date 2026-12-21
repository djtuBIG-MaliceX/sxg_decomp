// sub_365BE @ 0x365be size 0xae
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_365BE(int a1)
{
  __int16 v2; // cx
  _BYTE *v3; // edx
  char v4; // al
  __int16 v5; // cx
  _BYTE *v6; // edi
  __int16 result; // ax
  char v8; // al
  char v9; // al
  int v10; // eax
  int v11; // edx
  char v12; // [esp+10h] [ebp+8h]

  v2 = *(_WORD *)(a1 + 62);
  v3 = *(_BYTE **)(a1 + 44);
  *(_BYTE *)(a1 + 87) = *(_BYTE *)(a1 + 83);
  *(_BYTE *)(a1 + 88) = *(_BYTE *)(a1 + 84);
  *(_BYTE *)(a1 + 89) = *(_BYTE *)(a1 + 85);
  v4 = *(_BYTE *)(a1 + 6);
  *(_WORD *)(a1 + 66) = v2;
  v5 = *(_WORD *)(a1 + 64);
  *(_BYTE *)(a1 + 86) = v4;
  *(_WORD *)(a1 + 68) = v5;
  v6 = *(_BYTE **)(a1 + 36);
  if ( v3[29] == v3[30] && v4 == 3 && (result = (unsigned __int8)v6[100] - 64, v6[100] == 64) )
  {
    *(_BYTE *)(a1 + 6) = 5;
  }
  else
  {
    *(_BYTE *)(a1 + 6) = 4;
    v12 = v3[25];
    v8 = v6[101] - 64;
    if ( v8 > 0 )
    {
      v9 = byte_511E0[v8];
      if ( v12 > v9 )
        v12 = v9;
    }
    else
    {
      v12 -= v8 >> 1;
      if ( v12 > 63 )
        v12 = 63;
    }
    LOWORD(v10) = sub_36411((_BYTE *)a1, v12, v6[28]);
    *(_WORD *)(a1 + 64) = v10;
    LOBYTE(v10) = *(_BYTE *)(v11 + 30);
    return sub_364C8(v10, v11, a1);
  }
  return result;
}

