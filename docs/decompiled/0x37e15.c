// sub_37E15 @ 0x37e15 size 0x64
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37E15()
{
  char *v0; // esi
  int v1; // eax

  v0 = (char *)&unk_51350 + 6 * (unsigned __int8)byte_CF170;
  *(_DWORD *)&byte_CF171 = *(_DWORD *)v0;
  *(_WORD *)algn_CF175 = *((_WORD *)v0 + 2);
  v1 = 16 * (unsigned __int8)byte_CF170;
  *(_DWORD *)&byte_CF182 = *(_DWORD *)((char *)&unk_512D0 + v1);
  *(_DWORD *)&byte_CF186 = *(_DWORD *)((char *)&unk_512D0 + v1 + 4);
  unk_CF18A = *(_WORD *)((char *)&unk_512D0 + v1 + 8);
  unk_CF18E = *(_DWORD *)((char *)&unk_512DA + v1);
  unk_CF192 = *(_WORD *)((char *)&unk_512DA + v1 + 4);
  sub_37C62();
  sub_37C83();
  byte_CF186 = byte_51438[(unsigned __int8)byte_CF172];
  byte_CF18C = byte_CF173;
  return byte_CF173;
}

