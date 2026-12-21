// sub_357A0 @ 0x357a0 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_357A0(int a1, int a2)
{
  if ( (unsigned __int16)a2 < 4u && (unsigned __int16)a1 > 0x7C0u )
    a1 = 1984;
  return a1 + (a2 << 11);
}

