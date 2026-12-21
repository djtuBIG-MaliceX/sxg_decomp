// sub_30504 @ 0x30504 size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_30504()
{
  int v0; // eax
  unsigned __int8 v1; // al

  sub_3342B((unsigned __int16)word_E8CAC);
  while ( word_EB4B8 != 0 )
  {
    v1 = sub_30336();
    if ( v1 == 0 )
      break;
    v0 = v1 - 1;
    if ( v0 != 0 )
    {
      if ( v0 == 1 )
        sub_3048B();
    }
    else
    {
      sub_30412();
    }
  }
  sub_3328F();
  sub_32D72();
  sub_32BF5(4);
  sub_32C77(8);
  return sub_32700(16);
}

