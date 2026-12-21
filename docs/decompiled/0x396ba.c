// sub_396BA @ 0x396ba size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_396BA()
{
  char *v0; // esi
  int i; // edi
  char result; // al

  v0 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    result = sub_395DE((int)v0);
    v0 += 288;
  }
  return result;
}

