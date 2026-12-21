// sub_3CE06 @ 0x3ce06 size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_3CE06(unsigned __int8 a1)
{
  unsigned __int8 v1; // al
  int v2; // eax
  char v3; // cl

  v1 = a1;
  if ( a1 >= 6u )
    v1 = 2;
  v2 = 2 * v1;
  v3 = byte_517F8[v2];
  LOBYTE(v2) = byte_517F9[v2];
  byte_CF194 = v3;
  byte_CF195 = v2;
  sub_383FC(21);
  byte_CF1A2 = 0;
  return sub_383FC(34);
}

