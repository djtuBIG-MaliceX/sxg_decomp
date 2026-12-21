// sub_34342 @ 0x34342 size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_34342(char a1)
{
  char *v1; // ecx
  int i; // edx
  char result; // al

  v1 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    result = v1[7];
    if ( result == a1 )
      result = sub_3431F((int)v1);
    v1 += 288;
  }
  return result;
}

