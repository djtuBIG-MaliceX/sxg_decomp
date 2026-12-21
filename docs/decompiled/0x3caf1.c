// sub_3CAF1 @ 0x3caf1 size 0x33
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3CAF1(int a1)
{
  char *v1; // eax

  LOWORD(v1) = *(unsigned __int8 *)(a1 + 320);
  if ( (unsigned __int16)v1 < 0x40u )
  {
    v1 = &byte_CF260[288 * *(unsigned __int8 *)(a1 + 320)];
    v1[106] = *(_BYTE *)(a1 + 256);
    LOBYTE(v1) = v1[3];
    *(_BYTE *)(a1 + 256) = (_BYTE)v1;
  }
  return (char)v1;
}

