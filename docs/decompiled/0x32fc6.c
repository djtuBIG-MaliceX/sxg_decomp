// sub_32FC6 @ 0x32fc6 size 0x56
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_32FC6()
{
  word_F4540 -= 4;
  if ( word_F4540 < (byte_CF1C3 != 0 ? -362 : -128) )
  {
    byte_F4536 &= 6u;
    word_F4540 = byte_CF1C3 != 0 ? -362 : -128;
  }
  sub_3F333(520, word_F4540);
  return sub_3F333(526, word_F4540);
}

