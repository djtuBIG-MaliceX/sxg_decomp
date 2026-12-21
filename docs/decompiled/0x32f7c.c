// sub_32F7C @ 0x32f7c size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_32F7C()
{
  word_F453C -= 4;
  if ( word_F453C < -412 )
  {
    byte_F4536 &= 5u;
    word_F453C = -412;
  }
  sub_3F333(516, word_F453C);
  return sub_3F333(522, word_F453C);
}

