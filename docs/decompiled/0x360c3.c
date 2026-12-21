// sub_360C3 @ 0x360c3 size 0x66
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_360C3(int a1)
{
  __int16 v1; // cx
  char result; // al
  __int16 v3; // cx
  unsigned __int8 *v4; // edi
  int v5; // eax

  v1 = *(_WORD *)(a1 + 72);
  *(_BYTE *)(a1 + 94) = *(_BYTE *)(a1 + 91);
  *(_BYTE *)(a1 + 95) = *(_BYTE *)(a1 + 92);
  *(_BYTE *)(a1 + 96) = *(_BYTE *)(a1 + 90);
  result = *(_BYTE *)(a1 + 9);
  *(_WORD *)(a1 + 76) = v1;
  v3 = *(_WORD *)(a1 + 74);
  v4 = *(unsigned __int8 **)(a1 + 44);
  *(_BYTE *)(a1 + 93) = result;
  *(_WORD *)(a1 + 78) = v3;
  if ( v4[53] == v4[54] && result == 3 )
  {
    *(_BYTE *)(a1 + 9) = 5;
  }
  else
  {
    v5 = *(_DWORD *)(a1 + 36);
    *(_BYTE *)(a1 + 9) = 4;
    sub_35F12(v4[49], a1, *(_BYTE *)(v5 + 28));
    return sub_35FE9(a1, v4[54]);
  }
  return result;
}

