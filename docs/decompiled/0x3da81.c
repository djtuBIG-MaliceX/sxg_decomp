// sub_3DA81 @ 0x3da81 size 0x45
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DA81(unsigned __int8 *a1)
{
  byte_CF2C8[288 * a1[320]] = a1[330];
  byte_CF2CA[288 * a1[320]] = a1[331];
  nullsub_6((int)a1);
  return sub_3CC2E((int)a1);
}

