// sub_32F45 @ 0x32f45 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_32F45()
{
  word_F4538 -= 4;
  if ( word_F4538 < -256 )
  {
    byte_F4536 &= 3u;
    word_F4538 = -256;
  }
  return sub_3F333(546, word_F4538);
}

