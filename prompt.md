Создай C++ JUCE плагин для педали "Жужжь" — двухкаскадный LM386 overdrive 
с одной крутилкой (Drive).

АРХИТЕКТУРА (по схеме Acapulco Gold):

STAGE 1 (IC1 — входной усилитель LM386):
  1. Входной буфер + DC блок (1µ HPF, ~5Hz)
  2. Входной усилитель, контролируемый Drive (0-100%)
  3. Нелинейная функция (fast tanh для мягкого överdrive feel)
  4. Обратная связь ООС через 68k резистор (фиксирует коэффициент усиления)

INTER-STAGE (ключевой момент — контролирует шум и переходы):
  1. Развязывающий конденсатор 1µ 
  2. RC-фильтр для шумоподавления (4.7nF + ~1k источник)
     → Экспериментируй с разными значениями LPF
  3. Буфер для стабилизации сигнала перед IC2

STAGE 2 (IC2 — выходной усилитель LM386):
  1. Входной буфер IC2
  2. Нелинейный stage (такой же tanh как IC1 для консистентности)
  3. Обратная связь IC2 (68k, фиксирована)
  4. Выходная фильтрация:
     - HPF (блокирует DC, ~20Hz)
     - LPF для тонального контроля (фиксирован на ~4-6kHz для агрессивного звука)

OUTPUT:
  1. Компенсация громкости (чтобы Drive=0 и Drive=100 были одного уровня)
  2. Мягкая конечная компрессия (опционально, для "taming")
  3. Выход на .out (чистый сигнал без дополнительной обработки)

ПАРАМЕТРЫ JUCE:
  - Drive slider (0-100%):
    * Контролирует входной gain перед Stage 1
    * При 0% → почти чистый сигнал (может быть лёгкое колебание)
    * При 100% → жёсткий, граненый distortion

РЕАЛИЗАЦИЯ НА С++:

```cpp
class ZhuZhProcessor : public AudioProcessor {
public:
  // Параметры
  float driveAmount;
  
  // Фильтры (JUCE)
  juce::dsp::IIR::Filter<float> hpfInput;    // ~5Hz
  juce::dsp::IIR::Filter<float> lpfInter;    // ~4.7nF эквивалент (экспериментируй)
  juce::dsp::IIR::Filter<float> lpfOutput;   // ~4-6kHz
  juce::dsp::IIR::Filter<float> hpfOutput;   // ~20Hz
  
  void prepareToPlay(double sampleRate, int samplesPerBlock) {
    // Инициализируй фильтры с правильной частотой среза
    // HPF ~5Hz: используй коэффициенты для HPF
    // LPF inter: высокое значение (5-10kHz? экспериментируй)
    // LPF output: ~4-6kHz для агрессивного звука
    // HPF output: ~20Hz
  }
  
  void processBlock(AudioBuffer<float>& buffer, MidiBuffer& midiMessages) {
    auto* channelData = buffer.getWritePointer(0);
    
    for (int sample = 0; sample < buffer.getNumSamples(); ++sample) {
      float x = channelData[sample];
      
      // STAGE 1
      x = hpfInput.processSample(x);           // Убрать DC
      x *= driveAmount * 10.0f;                // Усиление (Drive)
      x = fastTanh(x);                         // Нелинейность IC1
      x *= 0.5f;                               // Масштаб после tanh
      
      // INTER-STAGE
      x = lpfInter.processSample(x);           // RC фильтр (шумоподавление)
      
      // STAGE 2
      x *= 1.0f;                               // Буфер IC2 (unity gain)
      x = fastTanh(x * 0.8f);                  // Нелинейность IC2 (мягче чем IC1)
      x *= 0.5f;                               // Масштаб
      
      // OUTPUT
      x = lpfOutput.processSample(x);          // Tone shaping (~4-6kHz)
      x = hpfOutput.processSample(x);          // Убрать DC
      x *= compensateLevel(driveAmount);       // Компенсация громкости
      
      channelData[sample] = x;
    }
  }
  
private:
  inline float fastTanh(float x) {
    // Быстрый tanh (polynomial approximation)
    if (x > 3.0f) return 1.0f;
    if (x < -3.0f) return -1.0f;
    return x * (27.0f + x * x) / (27.0f + 9.0f * x * x);
  }
  
  float compensateLevel(float drive) {
    // При drive=100, уровень может быть выше, чем drive=0
    // Этот коэффициент выравнивает
    return 1.0f / (0.3f + drive * 0.7f);  // Экспериментируй
  }
};
```

ЗВУКОВОЙ ХАРАКТЕР:
- Drive 0-20%: чистый сигнал с лёгким гудением
- Drive 20-50%: гуд, fuzzy overdrive
- Drive 50-80%: агрессивный distortion
- Drive 80-100%: wall of sound, жёсткий и граненый

ВАЖНЫЕ ДЕТАЛИ:
✓ Используй aluminium electrolytic capacitors (не танталум!) — в схеме сказано
✓ Feedback резисторы фиксированы (68k) — не параметризуй
✓ Inter-stage фильтр — это ключ к звуку. Экспериментируй с LPF частотой
✓ Нелинейность обоих каскадов должна быть fast tanh или polynomial
✓ Компенсация громкости обязательна — иначе Drive будет мегалаудом
✓ Output LPF (4-6kHz) убирает жёсткие высокие частоты после клипа

