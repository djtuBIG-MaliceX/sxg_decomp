// sub_33153 @ 0x33153 size 0xd1
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33153(int a1)
{
  unsigned __int8 v1; // al

  sub_3F075(a1, 1);
  sub_37F66(a1);
  sub_38240(a1);
  nullsub_8();
  sub_3F0AC(a1, 254);
  if ( (_BYTE)a1 != 0 )
  {
    if ( (unsigned __int8)a1 == 1 )
    {
      sub_32E67();
      if ( byte_CF1C3 == 1 )
      {
        sub_38882();
      }
      else if ( byte_CF1C4 != 127 )
      {
        v1 = byte_502C8[(unsigned __int8)byte_CF1C4];
        if ( v1 <= 0xFu )
          sub_3878F(byte_CF260[288 * v1 + 11], byte_CF260[288 * v1 + 108]);
      }
    }
    else if ( (unsigned __int8)a1 == 2 )
    {
      sub_32EB4();
    }
  }
  else
  {
    sub_32DF3();
  }
  nullsub_8();
  sub_3F37D(a1);
  if ( (_BYTE)a1 != 0 )
  {
    if ( (unsigned __int8)a1 == 1 )
    {
      sub_32F0D();
    }
    else if ( (unsigned __int8)a1 == 2 )
    {
      byte_F4536 |= 1u;
      word_F4540 = 0;
    }
  }
  else
  {
    sub_32ECD();
  }
  return sub_3F075(a1, 0);
}

