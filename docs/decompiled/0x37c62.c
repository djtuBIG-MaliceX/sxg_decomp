// sub_37C62 @ 0x37c62 size 0x21
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37C62()
{
  int v0; // eax
  char v1; // cl
  char result; // al

  v0 = 2 * (unsigned __int8)byte_CF171;
  v1 = byte_51540[v0];
  result = byte_51541[v0];
  byte_CF180[0] = v1;
  byte_CF181 = result;
  return result;
}

