// sub_2028B @ 0x2028b size 0x34
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_2028B(unsigned __int8 a1, unsigned __int8 *a2)
{
  word_CB910[*a2] = (((64 - a1) << 9) / 60) & 0x3FF;
  return sub_1F243(1u, a2);
}

