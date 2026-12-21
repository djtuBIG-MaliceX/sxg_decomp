// sub_37AD2 @ 0x37ad2 size 0x67
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_37AD2(int a1, int a2, int a3, unsigned __int8 *a4, int a5)
{
  int v5; // eax
  __int16 result; // ax

  *(_BYTE *)(a3 + 3) = 0;
  *(_DWORD *)(a3 + 44) = a4;
  *(_BYTE *)(a3 + 2) = 3;
  *(_BYTE *)(a3 + 143) = *(_BYTE *)(*(_DWORD *)(a5 + 36) + 12);
  sub_355AF(a1, a2, a3, a4, a5);
  if ( *a4 == 0xFF )
    v5 = *(_DWORD *)(*(_DWORD *)(*(_DWORD *)(a5 + 36) + 16) + 8);
  else
    v5 = dword_F45D8;
  dword_F45D0 += v5;
  result = sub_357FB(*(_WORD *)a3);
  if ( *(_WORD *)(a3 + 16) == 0 )
    return sub_37A2E(a3);
  return result;
}

