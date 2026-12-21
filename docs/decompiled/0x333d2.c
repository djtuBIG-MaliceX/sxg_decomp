// sub_333D2 @ 0x333d2 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_333D2(int a1)
{
  switch ( (_BYTE)a1 )
  {
    case 0:
      return sub_33153(0);
    case 0x14:
      return sub_33153(1);
    case 0x29:
      return sub_33153(2);
    case 0xFF:
      return sub_38CFA(0);
    default:
      return sub_383FC(a1);
  }
}

