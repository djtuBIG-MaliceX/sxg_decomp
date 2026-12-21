// sub_2FAB6 @ 0x2fab6 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_2FAB6(unsigned __int16 a1)
{
  int v1; // ecx
  int v2; // edx

  v1 = *(_DWORD *)(dword_E8C80 + 4);
  v2 = *(_DWORD *)dword_E8C80;
  while ( 1 )
  {
    if ( v2 == 0 )
      return 127;
    --v2;
    if ( (unsigned __int16)*(_DWORD *)v1 == a1 )
      break;
    v1 += 4;
  }
  return *(_BYTE *)(v1 + 2);
}

