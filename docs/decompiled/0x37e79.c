// sub_37E79 @ 0x37e79 size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37E79()
{
  int v0; // eax
  char result; // al

  sub_37C62();
  v0 = 16 * (unsigned __int8)byte_CF171;
  *(_DWORD *)&byte_CF182 = *(_DWORD *)((char *)&unk_512D0 + v0);
  *(_DWORD *)&byte_CF186 = *(_DWORD *)((char *)&unk_512D0 + v0 + 4);
  unk_CF18A = *(_WORD *)((char *)&unk_512D0 + v0 + 8);
  unk_CF18E = *(_DWORD *)((char *)&unk_512DA + v0);
  unk_CF192 = *(_WORD *)((char *)&unk_512DA + v0 + 4);
  sub_37C83();
  result = byte_51438[(unsigned __int8)byte_CF172];
  byte_CF186 = result;
  return result;
}

