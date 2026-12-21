// sub_3AE20 @ 0x3ae20 size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_3AE20()
{
  char *v0; // esi
  int i; // edi
  int result; // eax

  v0 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    result = sub_3AD0E((int)v0);
    v0 += 288;
  }
  return result;
}

