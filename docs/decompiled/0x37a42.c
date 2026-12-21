// sub_37A42 @ 0x37a42 size 0x90
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_37A42(int a1, int a2, int a3, unsigned __int8 *a4, _DWORD *a5)
{
  int v5; // eax
  int v6; // eax
  int v7; // eax
  __int16 result; // ax

  *(_BYTE *)(a3 + 2) = 3;
  *(_DWORD *)(a3 + 48) = a5[7];
  v5 = a5[8];
  *(_DWORD *)(a3 + 52) = v5;
  if ( *(_BYTE *)(v5 + 16) == 0xFF )
  {
    v7 = *(_DWORD *)(a3 + 52);
    *(_BYTE *)(a3 + 3) = 1;
    *(_BYTE *)(a3 + 143) = *(_BYTE *)(v7 + 27);
    sub_3BD70(a3, a5);
  }
  else
  {
    *(_BYTE *)(a3 + 3) = 2;
    *(_DWORD *)(a3 + 44) = a4;
    *(_BYTE *)(a3 + 143) = *(_BYTE *)(a5[9] + 12);
    sub_355AF(a1, a2, a3, a4, (int)a5);
    if ( *a4 == 0xFF )
    {
      v6 = *(_DWORD *)(*(_DWORD *)(a5[9] + 16) + 8);
      goto LABEL_6;
    }
  }
  v6 = dword_F45D8;
LABEL_6:
  dword_F45D0 += v6;
  result = sub_357FB(*(_WORD *)a3);
  if ( *(_WORD *)(a3 + 16) == 0 )
    return sub_37A2E(a3);
  return result;
}

