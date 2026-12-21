// sub_32232 @ 0x32232 size 0x61
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
bool __usercall sub_32232@<al>(unsigned __int8 *a1@<esi>)
{
  int v1; // eax
  int v2; // edi

  v1 = a1[105];
  BYTE1(v1) = a1[104];
  v2 = a1[106] | (v1 << 8);
  return sub_31B1C(v2) != 0
      || sub_30EAA(v2) != 0
      || dword_E8A04 == 2
      || a1[4] % 16 != 9
      || a1[7] == 0
      || (char)a1[104] > 125
      || byte_CF1E0 != 1;
}

