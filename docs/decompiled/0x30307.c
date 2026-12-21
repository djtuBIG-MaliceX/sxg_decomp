// sub_30307 @ 0x30307 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_30307(char a1)
{
  int result; // eax
  bool v2; // cf

  result = (unsigned __int16)word_EB4B0++;
  v2 = (unsigned __int16)word_EB4B0 < 0x2800u;
  byte_E8CB0[result] = a1;
  if ( !v2 )
    word_EB4B0 = 0;
  ++word_EB4B8;
  return result;
}

