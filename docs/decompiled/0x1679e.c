// sub_1679E @ 0x1679e size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1679E(int a1, int a2)
{
  int v2; // eax

  if ( a1 == 0 )
    return 0;
  v2 = (unsigned __int16)a2 >> 12;
  if ( (a2 & 0xFFFF0FFF) == 1 )
    return (unsigned __int8)byte_6D030[256 * ((unsigned __int16)a2 >> 12) + *(int *)((char *)&dword_6E030[v2] + a1) + a1];
  if ( (a2 & 0xFFFF0FFF) == 8 )
    return *(int *)((char *)&dword_6E070[v2] + a1);
  else
    return 0;
}

