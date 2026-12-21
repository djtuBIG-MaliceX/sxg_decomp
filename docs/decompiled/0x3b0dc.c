// sub_3B0DC @ 0x3b0dc size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
bool __stdcall sub_3B0DC(char a1, char a2, unsigned __int8 a3)
{
  return a1 == 0 && a2 == 0 && (byte_504C8[a3] & 0x40) != 0;
}

