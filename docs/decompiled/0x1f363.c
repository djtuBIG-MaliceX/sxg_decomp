// sub_1F363 @ 0x1f363 size 0x63
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1F363(char a1)
{
  switch ( a1 )
  {
    case 0:
      sub_1F27F(0x1Bu, byte_4C9E0);
      return sub_1F243(0x2Du, byte_4C9B0);
    case 1:
      sub_1F27F(0xAu, byte_4CA18);
      return sub_1F243(0x1Cu, byte_4C9FC);
    case 2:
      nullsub_3();
      sub_1F27F(0x1Bu, "$%&'()*+,-./0123456789:;<=>");
      return sub_1F243(0x4Fu, byte_4CA28);
    default:
      return sub_1F243(0x17u, byte_4CA94);
  }
}

