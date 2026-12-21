// sub_20857 @ 0x20857 size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_20857@<eax>(int result@<eax>, int a2@<ecx>)
{
  switch ( a2 )
  {
    case 3:
      return sub_282F6(190, result & 0xFFFF03FF);
    case 4:
      return sub_282F6(1, result & 0xFFFF03FF);
    case 5:
      return sub_282F6(17, result & 0xFFFF03FF);
    case 6:
      return sub_282F6(22, result & 0xFFFF03FF);
    case 7:
      return sub_282F6(13, result & 0xFFFF03FF);
    case 26:
      return sub_2053E(0, result);
    default:
      return result;
  }
}

