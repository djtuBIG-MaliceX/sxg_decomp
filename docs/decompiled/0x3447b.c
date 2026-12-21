// sub_3447B @ 0x3447b size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_3447B()
{
  word_E8A00 = (unsigned __int8)byte_CF1DB
             + 16
             * ((unsigned __int8)byte_CF1DA + 16 * (16 * (unsigned __int8)byte_CF1D8 + (unsigned __int8)byte_CF1D9 - 4));
  word_E8A08 = word_E8A00 / 10;
  return word_E8A00 / 10;
}

