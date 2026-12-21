// sub_39639 @ 0x39639 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_39639(int a1)
{
  char *v1; // eax
  unsigned __int8 v2; // al

  LOBYTE(v1) = *(_BYTE *)(a1 + 7);
  if ( (unsigned __int8)v1 > 1u )
  {
    v2 = (_BYTE)v1 - 2;
    if ( v2 >= 8u )
      v2 = 0;
    v1 = &byte_E6280[1264 * v2];
    *(_DWORD *)(a1 + 244) = v1;
  }
  return (char)v1;
}

