// sub_30336 @ 0x30336 size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_30336()
{
  __int16 v0; // ax
  int v1; // ecx
  char v2; // bl

  v0 = sub_302DA();
  v1 = (unsigned __int16)word_EB4B4++;
  v2 = byte_E8CB0[v1];
  if ( (unsigned __int16)word_EB4B4 >= 0x2800u )
    word_EB4B4 = 0;
  --word_EB4B8;
  sub_302F2(v0);
  return v2;
}

