// sub_3A7D1 @ 0x3a7d1 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3A7D1(int a1, int a2)
{
  int result; // eax
  _BYTE *v3; // ecx
  char v4; // dl

  result = a2;
  v3 = *(_BYTE **)(a2 + 28);
  if ( byte_CF1E0 == 1 && *(_BYTE *)(a1 + 7) == 1 )
    v3 = *(_BYTE **)(a2 + 32);
  *(_BYTE *)(a2 + 24) = v3[3];
  *(_BYTE *)(a2 + 26) = v3[9];
  *(_BYTE *)(a2 + 25) = v3[10];
  v4 = *(_BYTE *)(a1 + 6);
  if ( v4 == 2 )
    *(_BYTE *)(a2 + 27) = v3[8];
  else
    *(_BYTE *)(a2 + 27) = v4;
  return result;
}

