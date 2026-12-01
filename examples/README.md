# Examples Library
This library is meant to be used as a library for your own code; or as a framework to build your own components.

## Tested and Working Libs:
- [x] I2Srecording
- [x] EdgeImpulse_I2S_SD_16bit -- using the tflite model it matches very closely with edge impulse results.
- [ ] EdgeImpulse_I2S_SD -- Runs but doesn't match Edge Impulse
- [ ] EdgeImpulse_continuous_I2S -- Runs but doesn't match Edge Impulse
- [ ] EdgeImpulse_I2S_SD_24bitCompressed -- runs, matches edge impulse but terrible at classifying and the compression algorithm is slow, so it skips while sampling.
- [x] ESP_DL
- [x] ESP-DL-Model
- [x] ESP-DL-Transform
- [x] ESP-DL-Transform-Audio
- [x] ESP-DL-Transform-JTAG
- [x] FaucetDetectionModel
- [x] RecAndSort

## Example Summaries:
### RecAndSort
This is used for continuous recording and classification.

### FaucetDetectionModel
This is used specifically for the Faucet Detection Model. It's used as a test, to test the ESP-DL Transform and the ESP-DL classifications. However, a new model can take it's place.

### ESP_DL
This is equivalent to the FaucetDetectionModel where all the ESP-DL components are local instead of referenced from github.


