# core6502

Emulador e biblioteca reutilizável do microprocessador **MOS Technology 6502** escrito em **C++17**, projetado para servir como base para emuladores de computadores e consoles clássicos (como Apple I/II, Commodore 64, Atari 2600 e NES).

## Funcionalidades

- **Conjunto completo de instruções oficiais:** 56 instruções (151 opcodes) e todos os 12 modos de endereçamento, incluindo wraparound na Página Zero, ciclos extras por cruzamento de página e o bug de hardware do `JMP ($xxFF)`.
- **Modo Decimal (BCD) configurável:** suporte ao modo BCD NMOS em `ADC` e `SBC`, podendo ser desativado via `cpu.enableBCD = false` para compatibilidade com o Ricoh 2A03 (NES).
- **Interrupções de hardware e software:** suporte completo a `RESET`, `IRQ`, `NMI`, `BRK` e `RTI`.
- **Barramento desacoplado (`IBus`):** interface abstrata (`cpuRead` / `cpuWrite`) que permite conectar a CPU a qualquer mapeamento de memória ou periféricos.
- **Desmontador integrado:** método `disassemble()` com leitura não-destrutiva (`bReadOnly = true`) para depuração.

## Estrutura do Projeto

```text
core6502/
├── include/      # Headers públicos (CPU6502.hpp, IBus.hpp, Bus.hpp)
├── src/          # Implementação (CPU6502.cpp, Bus.cpp)
├── examples/     # Programa de demonstração (main.cpp)
├── tests/        # Suítes de teste do Klaus Dormann e testes de BCD
├── build/        # Artefatos gerados (.o, libm6502.a e executáveis)
└── Makefile
```

## Compilação e Testes

Requer `g++` (C++17) e `make`.

```bash
# Compila a biblioteca estática (build/libm6502.a) e o exemplo (build/m6502_emu)
make

# Compila apenas a biblioteca estática
make lib

# Executa todas as suítes de teste (Klaus Functional + Klaus Interrupt + BCD)
make test

# Remove os arquivos gerados
make clean
```

### Validação

A CPU é validada pelas suítes oficiais de **Klaus Dormann**:
- **6502 Functional Test** (`make klaus`): 30.646.177 instruções executadas até o endereço de sucesso `$3469` (incluindo testes de BCD).
- **6502 Interrupt Test** (`make test_int`): validação completa de `IRQ`, `NMI`, `BRK` e prioridades via porta de feedback mapeada no `IBus` até `$0AF5`.

## Uso como Biblioteca

Implemente a interface `IBus` com o mapa de memória do seu sistema e conecte à `CPU6502`:

```cpp
#include "CPU6502.hpp"
#include "IBus.hpp"

class MeuSistemaBus : public IBus {
public:
    uint8_t cpuRead(uint16_t addr, bool bReadOnly = false) override { /* ... */ }
    void cpuWrite(uint16_t addr, uint8_t data) override { /* ... */ }
};

int main() {
    MeuSistemaBus bus;
    CPU6502 cpu;
    cpu.connectBus(&bus);
    cpu.reset();

    while (true) {
        cpu.clock();
    }
}
```

Compile vinculando contra `build/libm6502.a`:

```bash
g++ -std=c++17 seu_projeto.cpp -I/caminho/para/m6502/include -L/caminho/para/m6502/build -lm6502 -o seu_projeto
```

## Licença

Distribuído sob a licença MIT. Veja [LICENSE](LICENSE) para mais detalhes.
