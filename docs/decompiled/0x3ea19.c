// sub_3EA19 @ 0x3ea19 size 0x4b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3EA19(_BYTE *a1)
{
  a1[256] &= 1u;
  if ( byte_CF1C3 == 0 && a1[256] == 1 )
    nullsub_6((unsigned __int8)byte_CF1C4);
  a1[316] = 0;
  a1[318] = 1;
  a1[327] = 67;
  return 1;
}

