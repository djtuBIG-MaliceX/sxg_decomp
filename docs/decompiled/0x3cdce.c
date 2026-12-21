// sub_3CDCE @ 0x3cdce size 0x38
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 __stdcall sub_3CDCE(unsigned __int8 a1)
{
  unsigned __int8 v1; // al
  int v2; // eax
  char v3; // cl

  v1 = a1;
  if ( a1 >= 9u || a1 >= 5u && a1 <= 7u )
    v1 = 4;
  v2 = 2 * v1;
  v3 = byte_51760[v2];
  LOBYTE(v2) = byte_51761[v2];
  byte_CF180[0] = v3;
  byte_CF181 = v2;
  return sub_383FC(1);
}

