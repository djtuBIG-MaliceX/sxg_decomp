// sub_15D06 @ 0x15d06 size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_15D06(_BYTE *a1, int a2, char a3)
{
  int i; // ecx

  for ( i = a2; i != 0; --i )
    *a1++ ^= a3;
}

