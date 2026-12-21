// sub_18503 @ 0x18503 size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_18503(int a1, int a2)
{
  int v3; // eax

  if ( a1 == 0 )
    return 5;
  v3 = 11025;
  if ( a2 == 11025 )
    return sub_18488(v3, a1, v3, 0xAC44u);
  v3 = 22050;
  if ( a2 == 22050 )
    return sub_18488(v3, a1, v3, 0xAC44u);
  if ( a2 != 44100 )
    return 8;
  return sub_18488(0x8133u, a1, 33075, 0xAC44u);
}

