// sub_37932 @ 0x37932 size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_37932()
{
  char *v0; // esi
  int i; // edi
  int result; // eax

  v0 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    sub_376C6(v0);
    result = sub_3431F((int)v0);
    v0 += 288;
  }
  return result;
}

