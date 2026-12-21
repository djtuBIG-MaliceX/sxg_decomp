// sub_19144 @ 0x19144 size 0x4a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_19144(_DWORD *a1)
{
  int v1; // esi

  v1 = a1[4];
  sub_18F67(v1 + a1[3], a1);
  sub_27F76(1);
  sub_173B3(4, 0, 1);
  sub_2AA94();
  sub_173B3(4, v1 - a1[4], 0);
  return sub_27F76(0);
}

