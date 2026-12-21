// sub_3AE51 @ 0x3ae51 size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_3AE51()
{
  char *v0; // esi
  int i; // edi
  int result; // eax

  v0 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    if ( v0[7] == 0 )
      result = sub_3431F((int)v0);
    v0 += 288;
  }
  return result;
}

