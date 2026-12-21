// sub_39692 @ 0x39692 size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_39692()
{
  char *v0; // esi
  int i; // edi
  int result; // eax

  v0 = byte_CF260;
  for ( i = 64; i != 0; --i )
  {
    sub_39E38(v0);
    sub_39E62(v0);
    result = sub_3459E((int)v0);
    v0 += 288;
  }
  return result;
}

