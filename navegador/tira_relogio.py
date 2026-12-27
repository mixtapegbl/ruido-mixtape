# tira da biblioteca o relogio do computador: no navegador quem conta o tempo e o jogo
import sys
p=sys.argv[1]
s=open(p).read()
i=s.index('#include <linux/fb.h>'); j=s.index('  void gpio_hi(uint32_t pin) { }')
s=s[:i]+'''namespace lgfx
{
 inline namespace v1
 {
  // no navegador quem conta o tempo e o simulador; aqui ninguem espera
  unsigned long millis(void) { return 0; }
  unsigned long micros(void) { return 0; }
  void delay(unsigned long) {}
  void delayMicroseconds(unsigned int) {}

'''+s[j:]
open(p,'w').write(s)
