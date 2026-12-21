// sub_2826E @ 0x2826e size 0x41
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOLEAN __stdcall sub_2826E(PLARGE_INTEGER Time)
{
  struct _TIME_FIELDS TimeFields; // [esp+0h] [ebp-18h] BYREF
  union _LARGE_INTEGER CurrentTime; // [esp+10h] [ebp-8h] BYREF

  KeQuerySystemTime(&CurrentTime);
  RtlTimeToTimeFields(&CurrentTime, &TimeFields);
  TimeFields.Milliseconds = 0;
  TimeFields.Second = 0;
  TimeFields.Minute = 0;
  TimeFields.Hour = 0;
  return RtlTimeFieldsToTime(&TimeFields, Time);
}

