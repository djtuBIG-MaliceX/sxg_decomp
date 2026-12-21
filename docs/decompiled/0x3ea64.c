// sub_3EA64 @ 0x3ea64 size 0x66
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3EA64(_BYTE *a1)
{
  sub_37791();
  if ( byte_502C8[(unsigned __int8)a1[256]] == 127 )
    a1[256] = 127;
  if ( byte_CF1C3 == 0 )
  {
    nullsub_6((unsigned __int8)byte_CF1C4);
    nullsub_6((unsigned __int8)a1[256]);
  }
  a1[316] = 0;
  a1[318] = 127;
  a1[327] = 68;
  return 127;
}

