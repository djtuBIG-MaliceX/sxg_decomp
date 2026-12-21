// sub_3D7DF @ 0x3d7df size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3D7DF(int a1)
{
  char v2; // cl

  if ( *(_BYTE *)(a1 + 307) != 0 || *(_BYTE *)(a1 + 309) != 127 )
    return 0;
  v2 = *(_BYTE *)(*(_DWORD *)(a1 + 272) + 12);
  *(_DWORD *)(a1 + 280) = a1 + 330;
  *(_BYTE *)(a1 + 309) = 127 - v2;
  return 1;
}

