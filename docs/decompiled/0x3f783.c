// sub_3F783 @ 0x3f783 size 0x196
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3F783(unsigned __int8 a1)
{
  if ( a1 > 8u )
  {
    if ( a1 == 9 )
    {
      if ( byte_F4677 == 0 )
      {
        sub_3F075(2u, 1);
        nullsub_8();
        sub_32EB4();
      }
      if ( word_F48F2 == 1 )
      {
        unk_F468E = -362;
        unk_F4688 = -362;
        sub_3F783(5);
      }
      else
      {
        unk_F468E = -128;
        unk_F4688 = -128;
        sub_39036();
        byte_F4906 = 0;
      }
      if ( word_F48F2 == 1 )
        word_F48D2 = 127;
      else
        word_F48D2 = word_F4904;
      if ( byte_F4677 == 0 )
      {
        if ( byte_F4900 == 0 )
        {
          sub_3F0AC(2u, 0xFCu);
          sub_3F37D(2u);
        }
        sub_32F35();
        sub_3F075(2u, 0);
      }
    }
    else if ( a1 == 255 )
    {
      byte_F4677 = 1;
      sub_3F783(0);
      sub_3F783(2);
      sub_3F783(9);
      byte_F4677 = 0;
    }
  }
  else if ( a1 >= 5u )
  {
    if ( word_F48F2 == 1 )
      sub_38882();
    else
      sub_39036();
  }
  else if ( a1 <= 1u )
  {
    sub_3F5F2(dword_F4896 & 0x7FFF, word_4FBF4[(unsigned __int8)byte_F4679]);
    sub_3F039(2u, (unsigned __int8 *)&byte_51664);
    sub_3F039(2u, (unsigned __int8 *)&byte_51668);
  }
  else if ( a1 <= 4u )
  {
    sub_389AD();
    sub_3F039(2u, (unsigned __int8 *)&dword_5166C);
  }
}

