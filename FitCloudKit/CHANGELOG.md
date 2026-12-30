# CHANGELOG

## V1.3.3-beta.28 build20261230002 (2026-12-30)

- FitCloudSocialMessaging now follows the app’s language by default and supports runtime language changes via `FCSMCompanion.locale`.
- FitCloudSocialMessaging now requires the `FitCloudSocialMessaging.bundle` resource bundle.
- Fixed incorrect login status reporting when two-step verification is canceled or cannot be displayed.

## V1.3.3-beta.27 build20261230001 (2026-12-30)

- Renamed `FitCloudWhatsApp` to `FitCloudSocialMessaging` and moved Telegram configuration into the plugin.
- Apps can now enable or disable WhatsApp, Telegram, and MAX individually at runtime.
- Added support for the updated on-demand voice message playback protocol.

## V1.3.3-beta.26 build20261229001 (2026-12-29)

- Improved voice message delivery for Telegram and MAX and added support for delivering missed MAX messages after reconnection.

## V1.3.3-beta.25 build20261225002 (2026-12-25)

- Apps must now set `FitCloudOption.telegramConfiguration` at SDK initialization to enable Telegram.
- Added optional callbacks that report the input language for recording or the source and target languages for translation when the watch requests a session.

## V1.3.3-beta.24 build20261225001 (2026-12-25)

- Fixed an issue that could prevent some chat images from displaying on compatible watches.

## V1.3.3-beta.23 build20261224001 (2026-12-24)

- Improved support for WhatsApp, Telegram, and MAX replies on compatible watches, including on-demand transcription of saved voice messages.

## V1.3.3-beta.22 build20261222001 (2026-12-22)

- Improved login synchronization for WhatsApp, Telegram, and MAX on compatible watches.
- Fixed an issue where watches could still display an old WhatsApp QR code after it was removed.
- Enabled automatic chat setup and removed the manual configuration and account management APIs.

## V1.3.3-beta.21 build20261218001 (2026-12-18)

- Added MAX (OneMe) login, messaging, and quick replies on compatible watches. MAX can run alongside WhatsApp and Telegram.
- Improved contact name updates, media delivery, and voice message handling for WhatsApp and Telegram.
- OTA updates now report localized error 90001 when a data segment still fails after three retries.

## V1.3.3-beta.20 build20261215001 (2026-12-15)

- Fixed an issue where querying the danmaku list from compatible UGREEN watches would fail to parse the device response.

## V1.3.3-beta.19 build20261214001 (2026-12-14)

- Added UGREEN danmaku management on compatible watches, including querying the full danmaku list, deleting a single danmaku by index, and a watch-side notification when the user enters the danmaku page.
- Danmaku color now uses the built-in color index from the UGREEN configuration instead of per-item color data.

## V1.3.3-beta.18 build20261211001 (2026-12-11)

- Added a reliability flag to V2 ECG waveform samples so apps can distinguish warm-up placeholder data from measured data, and added device capability reporting for the maximum companion workout duration, defaulting to 360 minutes when unspecified.

## V1.3.3-beta.17 build20261209002 (2026-12-09)

- Added SDNN, HRV, QRS direction, ST amplitude, measurement start time, and sampling rate to V2 ECG results, with support for V2 ECG history synchronization and continued legacy ECG compatibility.

## V1.3.3-beta.16 build20261209001 (2026-12-09)

- Fixed watch face transfers getting stuck on compatible watches and ensured repeated transfer failures end with an error.

## V1.3.3-beta.15 build20261208002 (2026-12-08)

- Improved device discovery filtering to reject unsupported device identifiers and incomplete advertisement data.

## V1.3.3-beta.14 build20261208001 (2026-12-08)

- Added Telegram login and messaging support, with WhatsApp and Telegram available individually or together on compatible watches.
- Added capability-based chat voice delivery and playback, and improved watch recording submission and media compatibility.
- Added device capability reporting for chat voice storage, Telegram, Max, and preset health monitoring durations.

## V1.3.3-beta.13 build20261207001 (2026-12-07)

- Filtered out suspected AIMA electric vehicle devices from device discovery results.

## V1.3.3-beta.12 build20261203002 (2026-12-03)

- Fixed a firmware compatibility issue that could cause UGREEN settings requests to fail or time out.

## V1.3.3-beta.11 build20261203001 (2026-12-03)

- Updated UGREEN player backgrounds to respect the 14 KB file size limit and the watch rotation setting.

## V1.3.3-beta.10 build20261201002 (2026-12-01)

- Fixed a rare crash that could occur when the scan timeout timer fired while scanning was being stopped or restarted.

## V1.3.3-beta.9 build20261201001 (2026-12-01)

- Added support for sending the UGREEN player background to compatible watches.
- Updated UGREEN player theme settings and danmaku colors on compatible watches.

## V1.3.3-beta.8 build20261130001 (2026-11-30)

- Fixed an issue where offline map downloads could fail on compatible watches.

## V1.3.3-beta.7 build20261129001 (2026-11-29)

- Added ride-hailing enter and exit notification callbacks for compatible watches.
- Improved Bluetooth session recovery after the Bluetooth manager resets, avoiding redundant reconnections and false disconnect notifications.

## V1.3.3-beta.6 build20261127001 (2026-11-27)

- Improved WhatsApp compatibility with updated watch firmware, contact name updates, and QR code validation.

## V1.3.3-beta.5 build20261118001 (2026-11-18)

- Fixed repeated reconnection loops after automatic login timeouts and added a notification recommending a watch reboot when login still times out after reconnection.

## V1.3.3-beta.4 build20261117001 (2026-11-17)

- Improved WhatsApp QR pairing recovery, duplicate direct-message handling, and speech recognition authorization for watch replies.

## V1.3.3-beta.3 build20261114002 (2026-11-14)

- Added device capability reporting for the number of wear days required to establish an HRV baseline, defaulting to 14 days when unspecified.
- Added network connectivity support for Alipay on compatible watches.

## V1.3.3-beta.2 build20261114001 (2026-11-14)

- Fixed WhatsApp speech-to-text replies not displaying correctly on compatible watches.
- Fixed WhatsApp image and sticker decoding compatibility on compatible watches.
- Improved WhatsApp voice transfer recovery and background speech recognition on older iOS versions, and added a three-minute limit for voice messages sent to watches.

## V1.3.3-beta.1 build20261111001 (2026-11-11)

- Improved WhatsApp connection recovery, chat identity consistency, message ordering, and duplicate reply handling.
- Improved WhatsApp image and voice compatibility, added App-language support and optional audio processing, and enhanced background speech-to-text replies.
- Fixed recording file transfers not completing correctly after a disconnect or receive timeout.

## V1.3.2 build20261028002 (2026-10-28)

- Released FitCloudKit 1.3.2 as a stable release.

## V1.3.2-beta.125 build20261028001 (2026-10-28)

- Added an API to send AI chat text to compatible devices, with capability reporting for on-device text display and AIAsking confirmation requirements.

## V1.3.2-beta.124 build20261027002 (2026-10-27)

- Added APIs to query and configure vibration intensity settings on compatible Huashengda watches.
- Fixed a firmware-side compatibility issue from SDK side.

## V1.3.2-beta.123 build20261027001 (2026-10-27)

- Added speech-to-text replies for WhatsApp on compatible watches.
- Added redelivery of pending WhatsApp messages after the watch reconnects and improved connection recovery.
- Improved WhatsApp image and sticker compatibility, media captions, and message type support.

## V1.3.2-beta.122 build20261020001 (2026-10-20)

- Replaced preferredAISolutionVendor with supportedAISolutionVendors to report all AI solution vendors supported by a device.
- Added an API and device capability reporting for enabling or disabling factory test OTA mode.
- Added exercise and resting heart rate alert capabilities and notifications, with compatible alert settings.
- Expanded device discovery and product type recognition, and added screen shape reporting for discovered devices.

## V1.3.2-beta.121 build20261015002 (2026-10-15)

- Added V2 schedule APIs and device capability reporting for compatible watches.

## V1.3.2-beta.120 build20261015001 (2026-10-15)

- Fixed an issue where device initialization could incorrectly report a timeout after the watch had responded successfully.

## V1.3.2-beta.119 build20261014002 (2026-10-14)

- Added device capability reporting for WhatsApp functionality on compatible watches.
- Added a hardware capability flag indicating when activity ring data is unavailable on the watch.
- Added a notification when the watch enters sleep mode.

## V1.3.2-beta.118 build20261014001 (2026-10-14)

- Improved WhatsApp companion image and sticker replies, preserving original media quality and enhancing reconnection reliability on compatible watches.

## V1.3.2-beta.117 build20260929002 (2026-09-29)

- Added V2 ECG measurement APIs and device capability reporting for compatible watches.

## V1.3.2-beta.116 build20260929001 (2026-09-29)

- Added APIs for UGREEN-compatible devices to coordinate recording pause and resume requests and manage device configuration.

## V1.3.2-beta.115 build20260927001 (2026-09-27)

- Fixed an issue where measurement records delivered through `OnRealTimeHealthMeasuringData:` became empty after the callback returned.
- Added a WhatsApp companion plugin that enables compatible watches to link an account and send and receive text, image, and voice messages.

## V1.3.2-beta.114 build20260922002 (2026-09-22)

- Added an API to query the display items supported by a companion workout type on compatible watches.

## V1.3.2-beta.113 build20260922001 (2026-09-22)

- Improved BLE command reliability during device disconnection and reconnection, ensuring pending requests complete with the correct error and multi-packet responses remain ordered.

## V1.3.2-beta.112 build20260918002 (2026-09-18)

- Added danmaku sending and clearing APIs for Ugreen-custom devices.

## V1.3.2-beta.111 build20260918001 (2026-09-18)

- Fixed an issue where queryTasksWithCompletion: returned garbled task data.

## V1.3.2-beta.110 build20260916002 (2026-09-16)

- Fixed a firmware-side compatibility issue from SDK side.

## V1.3.2-beta.109 build20260916001 (2026-09-16)

- Raised the minimum supported iOS version to iOS 15.0 to meet the requirements of Xcode 27.
- Removed the humidity field from FitCloudHourlyWeatherModel to ensure firmware compatibility.

## V1.3.2-beta.108 build20260911001 (2026-09-11)

- Added support for downloading, transferring, and managing offline maps on compatible watches.

## V1.3.2-beta.107 build20260910002 (2026-09-10)

- Optimized OTA transfer reliability and stability.

## V1.3.2-beta.106 build20260910001 (2026-09-10)

- Expanded device capability reporting for advanced watch faces and audio recording, including rotation, pause/resume, and ASR text requirements, and clarified related firmware capability property names.

## V1.3.2-beta.105 build20260907001 (2026-09-07)

- Fixed single-turn AI voice session callback sequencing so natural completion is no longer reported as cancellation and interruption callbacks precede exit.

## V1.3.2-beta.104 build20260903001 (2026-09-03)

- Refactored the public AI APIs around business-specific coordination sessions and added comprehensive integration guides.

## V1.3.2-beta.103 build20260901001 (2026-09-01)

- Added support for 410×494 square watch face size.
- Added APIs to play PCM audio on supported devices using Opus transport.
- Added an SDK initialization option that automatically corrects unreasonable user profile values by default and can be explicitly disabled.
- Added firmware capability flags for device file fetching, Opus audio playback, offline maps, and other device features.
- Improved capability validation and fallback handling for device file fetching and Opus audio playback.

## V1.3.2-beta.102 build20260831001 (2026-08-31)

- Removed the API for fetching song files from devices.
- Fixed an issue where fetching audio recording files from devices could fail.
- Renamed the API for reporting device AI authentication failures.
- Improved robustness of file downloads and packet parsing.

## V1.3.2-beta.101 build20260823001 (2026-08-23)

- Improved Opus streaming voice decoding quality.

## V1.3.2-beta.100 build20260821001 (2026-08-21)

- Fixed an issue for song file deletion.

## V1.3.2-beta.99 build20260820001 (2026-08-20)

- Improved Opus audio decoding.

## V1.3.2-beta.98 build20260818002 (2026-08-18)

- Removed the redundant interception of the watch language sync command.

## V1.3.2-beta.97 build20260818001 (2026-08-18)

- Changed the song and audio recording file deletion APIs to accept a file name instead of a file index.
- Introduced new APIs to query the details of a song file or an audio recording file on the device by file name.
- Introduced new APIs to fetch a song file or an audio recording file from the device over BLE and save it locally.

## V1.3.2-beta.96 build20260816001 (2026-08-16)

- Added support for 336×336 square watch face size.

## V1.3.2-beta.95 build20260815001 (2026-08-15)

- Included companion-workout metadata in workout-record descriptions.

## V1.3.2-beta.94 build20260813001 (2026-08-13)

- Expanded device-to-app companion workout periodic reports to include workout duration, distance, average cadence, GPS pace, and real-time speed.

## V1.3.2-beta.93 build20260812001 (2026-08-12)

- Fixed an issue for 579X platform flag recognition.

## V1.3.2-beta.92 build20260811001 (2026-08-11)

- Enhance the SDK compatibility.

## V1.3.2-beta.91 build20260810001 (2026-08-10)

- Enhance the SDK compatibility.

## V1.3.2-beta.90 build20260807002 (2026-08-07)

- Modified the ai audio recording command data format to be consistent with the latest firmware.

## V1.3.2-beta.89 build20260807001 (2026-08-07)

- Enhanced the stability of the SDK.

## V1.3.2-beta.88 build20260806001 (2026-08-06)

- Added support for Song File Sending feature. @see [Song File Sending](https://github.com/htangsmart/FitCloudPro-SDK-iOS/tree/master/Others/song-file-sending/SONG_FILE_SENDING_EN.md)

## V1.3.2-beta.87 build20260803001 (2026-08-03)

- Added `isCompanionWorkout` property to `FitCloudSportsRecordObject` to indicate whether the workout is a companion workout.
- Added `companionWorkoutInitiator` property to `FitCloudSportsRecordObject` for the companion workout initiator, see `FitCloudCompanionWorkoutInitiator`.

## V1.3.2-beta.86 build20260801001 (2026-08-01)

- Added `recordSummary` for data-sync records.

## V1.3.2-beta.85 build20260730001 (2026-07-30)

- Added support for Voice Ride Hailing feature. @see [Voice Ride Hailing](https://github.com/htangsmart/FitCloudPro-SDK-iOS/tree/master/Others/voice-ride-hailing/VOICE_RIDE_HAILING_EN.md)

## V1.3.2-beta.84 build20260727001 (2026-07-27)

- Fixed an issue where AI audio recording callback method was not working as expected.

## V1.3.2-beta.83 build20260724001 (2026-07-24)

- Fixed ANCS settings parsing issue for some devices.

## V1.3.2-beta.82 build20260715001 (2026-07-15)

- Enhanced SDK compatibility and addressed edge cases caused by firmware-side code logic issues.

## V1.3.2-beta.81 build20260710001 (2026-07-10)

- Added supplementary workout definitions.
- Introduced new API `+ (void) generateDailyAIHealthRecommendationsForDate:(NSDate*)date sleepData:(FitCloudSleepDataModel* _Nullable)sleepDataModel hrvData:(FitCloudHRVDataModel* _Nullable)hrvDataModel activityData:(FitCloudActivityDataModel* _Nullable)activityDataModel language:(NSString* _Nullable)language completion:(void (^__nullable)(FitCloudDailyAIHealthRecommendationsModel* _Nullable recommendations, NSError *_Nullable error))completion;` for generating daily AI health recommendations.

## V1.3.2-beta.80 build20260701001 (2026-07-01)

- Passcode length is now allowed to vary by device.

## V1.3.2-beta.79 build20260628001 (2026-06-28)

- Added flag to indicate whether should show sleep analysis in App.
- Added flag to indicate whether should hide time format setting in App.

## V1.3.2-beta.78 build20260624001 (2026-06-24)

- Added flag to indicate whether should hide shake to photo in App.

## V1.3.2-beta.77 build20260622001 (2026-06-22)

- Added humidity field to `FitCloudHourlyWeatherModel` .

## V1.3.2-beta.76 build20260618001 (2026-06-18)

- Added humidity field to weather information.

## V1.3.2-beta.75 build20260615001 (2026-06-15)

- Added flag to indicate whether should hide raise wake settings in App.
- Introduced new APIs and SDK callback methods related to AI audio recording features.

## V1.3.2-beta.74 build20260611001 (2026-06-11)

- Fixed an issue where switching to another device after a connection timeout caused confusion in multi-device connection management.
- Added some device side flags related to AI Chat/AI Recording/Call Recording/Ximalaya App.

## V1.3.2-beta.73 build20260610001 (2026-06-10)

- Introduced new SDK event `FITCLOUDEVENT_LOW_BATTERY_ALERT_NOTIFY` for low battery alert.
- Introduced new SDK callback method `- (void)onRealTimeDataMeasurementError:(FitCloudRealTimeDataMeasurementErrorCode)errorCode;` for real-time data measurement error.

## V1.3.2-beta.72 build20260609001 (2026-06-09)

- Added support for Yandex Maps notification app.

## V1.3.2-beta.71 build20260605001 (2026-06-05)

- Added flag to indicate whether should show battery percentage on Official App.
- Added flag to indicate whether enable power off feature on Official App.

## V1.3.2-beta.70 build20260604001 (2026-06-04)

- Fixed `+ (BOOL)isDeviceSupportNotificationApp:(FitCloudNotificationApp)app` API for the following notification apps: VK, Yandex Go, Yandex Market, Sberbank Online, Wildberries, Ozon, MAX, Gosuslugi, Avito, Gold Apple.

## V1.3.2-beta.69 build20260603001 (2026-06-03)

- Renamed companion workout related APIs and SDK callback methods.
- Fixed the issue in HRV monitoring settings.

## V1.3.2-beta.68 build20260601001 (2026-06-01)

- Fixed companion workout related data model.

## V1.3.2-beta.67 build20260531001 (2026-05-31)

- Renamed companion workout related APIs and SDK callback methods.

## V1.3.2-beta.66 build20260530001 (2026-05-30)

- Fixed the issue where the "Enable Prompt" option was missing in HRV monitoring settings.
- Changed ANCS notification apps configuration APIs.
- Added more notification app definitions: VK, Yandex Go, Yandex Market, Sberbank Online, Wildberries, Ozon, MAX, Gosuslugi, Avito, Gold Apple.

## V1.3.2-beta.65 build20260529001 (2026-05-29)

- Added support for 212×520 square watch face size.
- Added support for 410×480 square watch face size.

## V1.3.2-beta.64 build20260522001 (2026-05-22)

- Introduced new APIs for HRV features.
- Modified the binding command data format to be consistent with the latest firmware.

## V1.3.2-beta.63 build20260513001 (2026-05-13)

- Modified the future hourly weather command data format to be consistent with the firmware side.

## V1.3.2-beta.62 build20260429001 (2026-04-29)

- Fixed the unit of heart rate zone data in workout summary from minutes to seconds.

## V1.3.2-beta.61 build20260427001 (2026-04-27)

- Streamlined the unbinding flow by removing redundant command operations under certain conditions.

## V1.3.2-beta.60 build20260421001 (2026-04-21)

- Added support for the smart earrings product.
- Added support for querying the Bluetooth name and MAC address of the earbuds.

## V1.3.2-beta.59 build20260402001 (2026-04-02)

- Enhanced the stability of the SDK.

## V1.3.2-beta.58 build20260331001 (2026-03-31)

- Added more debug logs to facilitate troubleshooting.

## V1.3.2-beta.57 build20260317001 (2026-03-17)

- Introduced new API `+ (void)sendAIDietPlanWithResponseCode:(FitCloudAIDietPlanResponseCode)responseCode planText:(NSString* _Nullable)planText completion:(void (^__nullable)(BOOL succeed, NSError *_Nullable error))completion;` to send AI fat loss diet plan to the device.
- Added SDK callback method `- (void)onRequestAIFatLossDietPlan;` to notify the app that the device requests the AI fat loss diet plan data.

## V1.3.2-beta.56 build20260313001 (2026-03-13)

- Fixed GoMore heartrate zones.
- Fixed SleepScore data.

## V1.3.2-beta.55 build20260312002 (2026-03-12)

- Added flag to indicate whether the device supports AI-Chat.
- Added flag to indicate whether the device will use SCO as audio channel for AI-Chat.

## V1.3.2-beta.54 build20260312001 (2026-03-12)

- Added more SDK debug logs.

## V1.3.2-beta.53 build20260310001 (2026-03-10)

- Added `sleepScore` and `sleepEfficiency` properties to the sleep record.

## V1.3.2-beta.52 build20260309001 (2026-03-09)

- Added support for synchronization of GoMore heartrate zones data.

## V1.3.2-beta.51 build20260303001 (2026-03-03)

- Added support for GoMore algorithm V3.
- Workout summary data now supports VO2 max.
- Added support for synchronization of sleep-score and physical activity data.

## V1.3.2-beta.50 build20260225001 (2026-02-25)

- Fix API `+ (FitCloudSoCPlatformSeries) socPlatformSeries;` for 579X.

## V1.3.2-beta.49 build20260206001 (2026-02-06)

- Fix SDK callback method `- (void)onEarbudsStatusChangedTo:(FitCloudEarbudsStatusInfoModel*)latestStatusInfo;`.

## V1.3.2-beta.48 build20260203001 (2026-02-03)

- Fix API `+ (BOOL)isDeviceSupportAppNotification:(FITCLOUDMN) appNotification;` in some watch device.

## V1.3.2-beta.47 build20260202001 (2026-02-02)

- Fix AI-Chat related APIs:
  - Added SDK callback method `- (void)onAIChatDeltaOpusVoiceData:(NSData *_Nullable)deltaOpusVoiceData decodedDeltaVoiceData:(NSData *_Nullable)deltaVoiceData;` to notify that incremental voice data has been received during ai-chat session.

## V1.3.2-beta.46 build20260201001 (2026-02-01)

- Fix AI-Chat related APIs:
  - Remove SDK callback method `- (void)onRequestInitiateAIChat;`.
  - Remove SDK callback method `- (void)onRequestTerminateAIChat;`.
  - Added SDK callback method `- (void)onAIChatSessionEvent:(FitCloudAIChatSessionEvent)event;` to notify the app that the device requests an AI-Chat event.

## V1.3.2-beta.45 build20260128002 (2026-01-28)

- Introduced new APIs to configure and query the enable state of on-device voice wake-up.

## V1.3.2-beta.44 build20260128001 (2026-01-28)

- Fix workout slot edit related APIs:
  - Remove API `+ (void)editWorkoutSlotsOnWatch:(NSArray<FitCloudWorkoutSlotEditModel*>*)workoutSlots completion:(FitCloudCompletionHandler _Nullable)completion;`.
  - Introduced new API `+ (void)queryEditableWorkoutSlotsOnWatchWithCompletion:(void (^_Nullable)(BOOL success, NSArray<FitCloudEditableWorkoutSlotModel *> *_Nullable workoutSlots, NSError *_Nullable error))completion;` to query editable workout slots on the watch.
  - Introduced new API `+ (void)updateEditableWorkoutSlotsOnWatch:(NSArray<FitCloudEditableWorkoutSlotModel*>*)workoutSlots completion:(FitCloudCompletionHandler _Nullable)completion` to update editable the workout slots on the watch.

## V1.3.2-beta.43 build20260127001 (2026-01-27)

- Fix an issue for API `+ (void)sendFutureHourlyWeathers:(NSArray<FitCloudHourlyWeatherModel *> *_Nonnull)hourlyWeathers completion:(FitCloudCompletionHandler _Nullable)completion;`.

## V1.3.2-beta.42 build20260126001 (2026-01-26)

- Fix AI–Chat related APIs:
  - Remove API `+ (void)terminateAIChatSessionIfNeeded:(FitCloudCompletionHandler _Nullable)completion;`.
  - Added new API `+ (void)reportAIChatSessionInitiateFailedOrTerminated:(FitCloudCompletionHandler _Nullable)completion;` to notify the device the AI chat session initiate failed or already terminated.
  - Added new API `+ (void)reportAIChatSessionInitiateSuccess:(void (^_Nullable)(BOOL success, BOOL deviceEncounteredException, NSError *_Nullable error))completion;` to notify the device the AI chat session initiated success, if the API callback parameter `deviceEncounteredException` is true, the app must terminate the AI chat.
- Introduce new API `+(void) queryDeviceSerialNumberWithCompletion:(void(^_Nullable)(BOOL success, NSString* _Nullable sn, NSError* _Nullable error)) completion;` to query the serial number of the device, only avaliable on some devices.
- Introduce new API `+ (void)editWorkoutSlotsOnWatch:(NSArray<FitCloudWorkoutSlotEditModel*>*)workoutSlots completion:(FitCloudCompletionHandler _Nullable)completion;` to edit the workout slots on watch, only avaliable on some devices.
- Introduce new API `+ (void)sendFutureHourlyWeathers:(NSArray<FitCloudHourlyWeatherModel *> *_Nonnull)hourlyWeathers completion:(FitCloudCompletionHandler _Nullable)completion;` to send future hourly weather to the device, only available on some of the watch devices.
- Introduce new API `+ (FitCloudSoCPlatformSeries) socPlatformSeries;` to query the SoC platform series.

## V1.3.2-beta.41 build20260124001 (2026-01-24)

- Introduced new API `+ (void)restartSession;` to disconnect the currently connected device and re-initiates the login process using the previously authenticated user ID. This method is typically invoked as a recovery action when an error occurs during the automatic login process.

## V1.3.2-beta.40 build20260123001 (2026-01-23)

- Optimized ANCS handling logic during device connection to improve stability and compatibility.

## V1.3.2-beta.39 build20260113001 (2026-01-13)

- Introduced new APIs for AI-Chat features.
  - StarBurst AI bridge:
    - Added new API `+ (void)sendStarBurstAIBridgeData:(NSData *)data;` to send AI bridge data to the device.
    - Added SDK callback method `- (void)onStarBurstAIBridgeDataReceived:(NSData *)data;`, which will be called when receive AI bridge data from the device.
  - AI-Chat:
    - Added SDK callback method `- (void)onRequestInitiateAIChat;`, which will be called when the device requests to initiate an AI-Chat session.
    - Added SDK callback method `- (void)onRequestTerminateAIChat;`, which will be called when the device requests to terminate the current AI-Chat session.
    - Added new API `+ (void)terminateAIChatSessionIfNeeded:(FitCloudCompletionHandler _Nullable)completion;` to allow the app to proactively terminate the current AI-Chat session.

## V1.3.2-beta.38 build20260111001 (2026-01-11)

- Added device product type definition.

## V1.3.2-beta.37 build20260109002 (2026-01-09)

- Introduced new API `+ (void)queryDevicePasscodeWithCompletion:(void (^__nullable)(BOOL succeed, BOOL enabled, NSString *_Nullable passcode, NSError *_Nullable error))completion;` to query the device passcode.

## V1.3.2-beta.36 build20260109001 (2026-01-09)

- Added a flag to identify the manufacturer for AI e-badge compatibility.
- Fixed an issue where the callback method of `+ (void)enterDFUModeWithBlock:(FitCloudEnterDFUModeResultBlock _Nullable)block;` was not invoked.

## V1.3.2-beta.35 build20260108001 (2026-01-08)

- Fixed an issue where the SDK would crash when the device was unbound.

## V1.3.2-beta.34 build20260106001 (2026-01-06)

- Enhanced connection options for iOS 26.2 and later.

## V1.3.2-beta.33 build20251228002 (2025-12-28)

- Added flag to indicate whether the device supports earbuds related APIs.

## V1.3.2-beta.32 build20251228001 (2025-12-28)

- Introduced new APIs for the earbuds product.
  - EQ mode:
    - Added new API `+ (void)queryEarbudsEqualizerWithCompletion:(void (^_Nullable)(BOOL success, FitCloudPresetEQ currentEQ, NSError *_Nullable error))completion;` to query the current equalizer preset of the earbuds.
    - Added new API `+ (void)setEarbudsEqualizer:(FitCloudPresetEQ)eq completion:(FitCloudCompletionHandler _Nullable)completion;` to set the equalizer preset for the earbuds.
    - Added SDK callback method `- (void)onEarbudsEqualizerChangedTo:(FitCloudPresetEQ)latestEQ;`, which will be called when the earbuds equalizer preset has changed from the earbuds side.
  - Noise reduction mode:
    - Added new API `+ (void)queryEarbudsNoiseReductionModeWithCompletion:(void (^_Nullable)(BOOL success, FitCloudNoiseReductionMode mode, NSError *_Nullable error))completion;` to query the current noise reduction mode of the earbuds.
    - Added new API `+ (void)setEarbudsNoiseReductionMode:(FitCloudNoiseReductionMode)mode completion:(FitCloudCompletionHandler _Nullable)completion;` to set the noise reduction mode for the earbuds.
    - Added SDK callback method `- (void)onEarbudsNoiseReductionModeChangedTo:(FitCloudNoiseReductionMode)latestMode;`, which will be called when the earbuds noise-reduction mode has changed from the earbuds side.
  - Low latency mode:
    - Added new API `+ (void)queryEarbudsLowLatencyModeWithCompletion:(void (^_Nullable)(BOOL success, FitCloudLowLatencyMode mode, NSError *_Nullable error))completion;` to query the current low latency mode of the earbuds.
    - Added new API `+ (void)setEarbudsLowLatencyMode:(FitCloudLowLatencyMode)mode completion:(FitCloudCompletionHandler _Nullable)completion;` to set the low latency mode for the earbuds.
    - Added SDK callback method `- (void)onEarbudsLowLatencyModeChangedTo:(FitCloudLowLatencyMode)latestMode;`, which will be called when the earbuds low-latency mode has changed from the earbuds side.
  - Earbuds status:
    - Added new API `+ (void)queryEarbudsStatusWithCompletion:(void (^_Nullable)(BOOL success, FitCloudEarbudsStatusInfoModel*_Nullable statusInfo, NSError *_Nullable error))completion;` to query the current status information of the earbuds.
    - Added SDK callback method `- (void)onEarbudsStatusChangedTo:(FitCloudEarbudsStatusInfoModel*)latestStatusInfo;`, which will be called when the earbuds status has changed from the earbuds side.
  - Earbuds firmware version:
    - Added new API: `+ (void)queryEarbudsStatusWithCompletion:(void (^_Nullable)(BOOL success, FitCloudEarbudsStatusInfoModel*_Nullable statusInfo, NSError *_Nullable error))completion;` to query the current status information of the earbuds.
  - Earbuds find:
    - Added new API `+ (void)queryEarbudsFindStatusInfoWithCompletion:(void (^_Nullable)(BOOL success, FitCloudEarbudsFindStatusInfoModel*_Nullable statusInfo, NSError *_Nullable error))completion;` to query the find status information of the earbuds.
    - Added new API `+ (void)findEarbudWithSide:(FitCloudEarbudSide)side completion:(FitCloudCompletionHandler _Nullable)completion;` to trigger the find earbud function for the specified side.
    - Added new API `+ (void)stopFindEarbudWithSide:(FitCloudEarbudSide)side completion:(FitCloudCompletionHandler _Nullable)completion;` to stop the find earbud function for the specified side.
    - Added SDK callback method `- (void)onEarbudsFindStatusChangedWithEvent:(FitCloudEarbudFindEvent)findEvent;`, which will be called when he earbuds find-my status has changed caused by a specific event.

## V1.3.2-beta.31 build20251224001 (2025-12-24)

- Fixed some issues for constellation & fortune API.

## V1.3.2-beta.30 build20251223001 (2025-12-23)

- Fixed an issue for task-sending API.

## V1.3.2-beta.29 build20251221001 (2025-12-21)

- Introduced new APIs for the `855A-Constellation&Fortune` product.
  - Today's fortune data:
    - Added SDK callback method `- (void)onRequestTodayFortuneData;`, which will be called when the watch requests today's fortune data.
    - Added new API `+ (void)sendTodayFortuneData:(FitCloudTodayFortuneDataModel *)fortuneData withCompletion:(FitCloudCompletionHandler _Nullable)completion;` to send today's fortune data to the watch.
  - Talisman:
    - Added new API `+ (void)sendTalismanData:(FitCloudTalismanDataModel *)talismanData withCompletion:(FitCloudCompletionHandler _Nullable)completion;` to send talisman data to the watch.
    - Added new API `+ (void)querySelectedTalismanWithCompletion:(void (^_Nullable)(BOOL success, FitCloudTalismanType talisman, NSError *_Nullable error))completion;` to query current talisman selected from watch side and about to display on the app side.
    - Added SDK callback method `- (void)onShareTalismanToLover:(FitCloudTalismanType)talisman;`, which will be called when the watch requests to share the talisman to the lover.
  - Yoga audio:
    - Added new API `+ (void)queryYogaAudioInfoWithCompletion:(void (^_Nullable)(BOOL success, FitCloudYogaAudioType currentYogaAudioType, NSDate * _Nullable lastUploadDate, NSError *_Nullable error))completion;` to query yoga audio info from watch side.
    - Added SDK callback method `- (void)onRequestYogaAudio;`, which will be called when the watch requests yoga audio file.
    - Added new API `+ (void)sendYogaAudio:(NSString *_Nonnull)audioFilePath progress:(void(^_Nullable)(CGFloat progress))progressHandler completion:(void(^_Nullable)(BOOL success, CGFloat avgSpeed, NSError *_Nullable error))completionHandler;` to send yoga audio file to the watch.
    - Added new API `+ (void)cancelSendYogaAudioIfNeededWithCompletion:(void(^_Nullable)(BOOL success, NSError *_Nullable error))completion;` to cancel sending yoga audio file if needed.

## V1.3.2-beta.28 build20251217001 (2025-12-17)

- Added `hasSetFireTime` property for `FitCloudTaskModel`, indicating whether the task has set a fire time.
- Introduced new API `+ (void)redeemTaskRewardWithCompletion:(FitCloudCompletionHandler _Nullable)completion;` to redeem the total task rewards.

## V1.3.2-beta.27 build20251216001 (2025-12-16)

- Trying to log out a user from the watch when manually disconnect or app terminates.

## V1.3.2-beta.26 build20251209001 (2025-12-09)

- Renamed `GPay` to `Google Wallet`.

## V1.3.2-beta.25 build20251208001 (2025-12-08)

- Added flag to indicate whether the watch supports ai-tranlsation feature for `蝶唯`.

## V1.3.2-beta.24 build20251201001 (2025-12-01)

- Added repeat options support for classroom mode settings.

## V1.3.2-beta.23 build20251119001 (2025-11-19)

- Fixed an issue where the app would fail to auto-reconnect to the watch in certain scenarios after exiting DFU mode.

## V1.3.2-beta.22 build20251118001 (2025-11-18)

- Added SDK callback `- (void)onWatchSideDidConfirmedLLMQuestion` to notify the app that the watch has confirmed the current question and will forward it to the LLM (large language model). This method is only supported on select watch models that implement LLM-question ASR-result confirmation.
- Introduced new API `+ (void)sendLLMQuestionASRResult:(nullable NSString *)text errorCode:(FitCloudASRErrorCode)errorCode completion:(FitCloudCompletionHandler _Nullable)completion` to send the ASR result of an LLM question to the watch. This method is only supported on select watch models that implement LLM-question ASR-result confirmation. Do **not** call it on unsupported devices. Always verify device capability before use.

## V1.3.2-beta.21 build20251114002 (2025-11-14)

- Updated the parsing logic for pre-calculated workout summary data from watch devices to accommodate the latest Bluetooth communication protocol.

## V1.3.2-beta.20 build20251114001 (2025-11-14)

- Added support for 160×128 square watch face size.

## V1.3.2-beta.19 build20251113001 (2025-11-13)

- Changed the commands for sending the last two months of menstrual-cycle data to Titan watches.
- Update the definition of `LLMRESULTTYPE` to add `LLMRESULTTYPE_INTERNETCONNECTIONOFFLINE` and `LLMRESULTTYPE_UNKNOWNERROR`.
- Update the definition of `FITCLOUDAIPHOTOGENRESULT`, changing `FITCLOUDAIPHOTOGENRESULT_NETWORK_ERROR` to `FITCLOUDAIPHOTOGENRESULT_NETWORK_CONNECTION_OFFLINE`.
- Updated the ASR result-sending API: replaced `+ (void)sendASRResult:(NSString *)text completion:(FitCloudCompletionHandler _Nullable)completion` with `+ (void)sendASRResult:(nullable NSString *)text errorCode:(FitCloudASRErrorCode)errorCode completion:(FitCloudCompletionHandler _Nullable)completion`.

## V1.3.2-beta.18 build20251107001 (2025-11-07)

- Prevent auto-login when connecting to an unbound device.
- Added support for sending the last two months of menstrual-cycle data to Titan watches. See `FitCloudKit+Titan.h` for details.

## V1.3.2-beta.17 build20251104002 (2025-11-04)

- Added support for 128×160 square watch face size.

## V1.3.2-beta.16 build20251104001 (2025-11-04)

- Renamed several API methods and polished the related comments.

## V1.3.2-beta.15 build20251103001 (2025-11-03)

- Modified the SDK initialization method to return a boolean indicating success instead of the FitCloudKit object.
- Introduce new sdk initialize option `logLevel` to set the minimum log level for the SDK.
- Introduce new sdk initialize option `includeTimestampInLogs` to indicate whether to include the timestamp in the log messages.
- Renamed the SDK log message callback Method from `- (void)OnLogMessage:(NSString *)message level:(FITCLOUDKITLOGLEVEL)level;` to `- (void)onLogMessage:(NSString *)message level:(FITCLOUDKITLOGLEVEL)level subsystem:(NSString *)subsystem category:(NSString *)category;`.
- Additional SDK stability improvements and performance optimizations.

## V1.3.2-beta.14 build20251031001 (2025-10-31)

- Updated the task-sending API to allow setting `totalTaskCount` and `totalCoinsEarned` even when the task list is empty or `nil` .
- Additional SDK stability improvements and performance optimizations.

## V1.3.2-beta.13 build20251030002 (2025-10-30)

- Renamed some API method name.

## V1.3.2-beta.12 build20251030001 (2025-10-30)

- Introduce new API `+ (void)fetchInstallableWatchfaceSlotCountWithCompletion:(void (^_Nullable)(BOOL success, NSNumber *_Nullable slotCount, NSArray<NSNumber*>* _Nullable slotIndexArray, NSError *_Nullable error))completion` to fetch the count of watchface slots that support installing cloud or custom watchfaces.

## V1.3.2-beta.11 build20251029001 (2025-10-29)

- Added a new `desc` property to the `FitCloudTaskModel` for task-detail descriptions.
- Updated the task-sending API to `+ (void)sendTasks:(NSArray<FitCloudTaskModel *> *_Nullable)tasks totalTaskCount:(NSUInteger)totalTaskCount totalCoinsEarned:(NSUInteger)totalCoinsEarned completion:(FitCloudCompletionHandler _Nullable)completion`, enabling tasks to be sent to the watch in batches to prevent memory exhaustion caused by transmitting too much data at once.

## V1.3.2-beta.10 build20251027001 (2025-10-27)

- Introduce new sdk initialize option `onlyUsedForConnectingEarbudCase` to optimize the connection process for earbud cases.

## V1.3.2-beta.9 build20251026001 (2025-10-26)

- Added more SDK debug logs.

## V1.3.2-beta.8 build20251024001 (2025-10-24)

- Introduced new APIs for AI diet features.

## V1.3.2-beta.7 build20251023001 (2025-10-23)

- Fixed the issue where heart-rate data parsing failed in motion-based games.

## V1.3.2-beta.6 build20251022001 (2025-10-22)

- Added support for enabling and disabling the game heart-rate feature.

## V1.3.2-beta.5 build20251021001 (2025-10-21)

- Enhanced the auto-binding and login flow for improved stability and speed.

## V1.3.2-beta.4 build20251020001 (2025-10-20)

- Added `Zalo` business-card definition.
- Motion-based games now support heart-rate data.
- Added more SDK debug logs to help diagnose watch-connection stability.

## V1.3.2-beta.3 build20251018001 (2025-10-18)

- Added more SDK debug logs.

## V1.3.2-beta.2 build20251017002 (2025-10-17)

- Adjusted the localization of the description in the returned error userInfo to English.

## V1.3.2-beta.1 build20251017001 (2025-10-17)

- Block device scanning during the connection process.
- Added `FITCLOUDEVENT_PERIPHERAL_SCANSTART_ERROR_NOTIFY` event to notify when device scan starts with error.
- Added more SDK debug logs.

## V1.3.1 build20251013001 (2025-10-13)

- Release FitCloudKit V1.3.1 build20251013001.

## V1.3.1-beta.59 build20251011001 (2025-10-11)

- Renamed `breathe rate` to `respiratory rate`.
- Refined several code comments for clarity.

## V1.3.1-beta.58 build20251010001 (2025-10-10)

- Added new workout types for watch GPS interconnection: hiking, trail running, and marathon.

## V1.3.1-beta.57 build20250925001 (2025-09-25)

- Added support for querying GoMore algorithm key with specified version.
- Updated the parsing logic for pre-calculated workout summary data from watch devices to accommodate the latest Bluetooth communication protocol.

## V1.3.1-beta.56 build20250923001 (2025-09-23)

- Added support for parsing pre-calculated workout summary data from the watch device.

## V1.3.1-beta.55 build20250921001 (2025-09-21)

- Prevent data synchronization and execution of other commands during OTA upgrade process.

## V1.3.1-beta.54 build20250920001 (2025-09-20)

- Added more SDK debug logs.

## V1.3.1-beta.53 build20250911001 (2025-09-11)

- Added SDK initialization option `secsPairingRequestConfirmTimeOut` to configure the timeout period for awaiting pairing confirmation from the watch device.

## V1.3.1-beta.52 build20250830001 (2025-08-30)

- Fixed some Italian translations.

## V1.3.1-beta.51 build20250829001 (2025-08-29)

- Added flag to indicate whether the watch device should disable wechat sports feature.
- Added flag to indicate whether the watch device should disable blood pressure private mode feature.

## V1.3.1-beta.50 build20250825001 (2025-08-25)

- Watch face size support for 402x402 square.

## V1.3.1-beta.49 build20250821001 (2025-08-21)

- Added `FitCloudDeviceSideLocationRequestPurposeGPSWorkoutAccurate` purpose for requesting precise location during GPS workouts.

## V1.3.1-beta.48 build20250820001 (2025-08-20)

- Added support for Khmer localization.

## V1.3.1-beta.47 build20250818001 (2025-08-18)

- Fixed an issue where emotion data synchronization was not working properly.

## V1.3.1-beta.46 build20250816001 (2025-08-16)

- Added support for emotion monitoring settings.

## V1.3.1-beta.45 build20250811001 (2025-08-11)

- Fixed an issue when creating AI photo file and incoming call photo file.

## V1.3.1-beta.44 build20250810001 (2025-08-10)

- Added support for syncing emotion data from the watch device.

## V1.3.1-beta.43 build20250808001 (2025-08-08)

- Introduced new APIs for incoming call photo features.
- Added support for Google Pay/Google Drive/JioHotstar/Paytm App notifications.
- Added AQI (Air Quality Index) parameter to weather data.
- Added support for body temperature unit preference settings (Celsius/Fahrenheit).

## V1.3.1-beta.42 build20250806001 (2025-08-06)

- Fixed an issue where the `FitCloudClassroomModeSettingsModel` class was not being declared correctly.

## V1.3.1-beta.41 build20250805001 (2025-08-05)

- Introduce the `+ (void)setClassroomMode:(FitCloudClassroomModeSettingsModel *_Nonnull)classroomModeSetting completion:(FitCloudCompletionHandler _Nullable)completion` and `+ (void)queryClassroomModeSettingWithCompletion:(void (^_Nullable)(BOOL success, FitCloudClassroomModeSettingsModel *_Nullable classroomModeSetting, NSError *_Nullable error))completion` API for classroom mode settings features.
- Introduce the `+ (void)sendFestivalWishArray:(NSArray<FitCloudFestivalWishTimeModel *> *)wishArray completion:(FitCloudCompletionHandler _Nullable)completion` API for sending festival wishes to the watch device.

## V1.3.1-beta.40 build20250728001 (2025-07-28)

- Watch face size support for 160x86 square.
- Added a patch to fix an issue on iOS 26 where Realtek-based devices could not complete one-click pairing with the call audio Bluetooth.

## V1.3.1-beta.39 build20250718001 (2025-07-18)

- Fixed an issue where loading bound user information would fail.

## V1.3.1-beta.38 build20250702001 (2025-07-02)

- Updated the GPS location data request callback API from `- (void)onRequestGPSLocationData` to `- (void)onWatchSideRequestGPSLocationDataWithPurpose:` to provide purpose information when the watch requests GPS location data.

## V1.3.1-beta.37 build20250623001 (2025-06-23)

- Removed the `clearTranssionInfinixWatchMenstrualCorrectedDataInfoWithCompletion:` API for `Transsion Infinix` devices.
- Introduce the `clearTranssionInfinixWatchMenstrualCorrectedStartDayWithCompletion:` API to clear the menstrual corrected start day for `Transsion Infinix` devices.
- Introduce the `clearTranssionInfinixWatchMenstrualCorrectedEndDayWithCompletion:` API to clear the menstrual corrected end day for `Transsion Infinix` devices.

## V1.3.1-beta.36 build20250620001 (2025-06-20)

- Introduced new APIs to query game playing statistics.

## V1.3.1-beta.35 build20250618001 (2025-06-18)

- Added `onWatchSideToggleTranslatedTextVoicePlayingState:` callback method to notify the watch side toggle translated text voice playing state.

## V1.3.1-beta.34 build20250529001 (2025-05-29)

- Removed compilation of certain files that may cause symbol conflicts.
- Added flag to indicate whether the watch device supports world clock features.

## V1.3.1-beta.33 build20250526001 (2025-05-26)

- Modified the commands for world clock features.
- Added flag to indicate whether the watch device supports querying supported languages.

## V1.3.1-beta.32 build20250520001 (2025-05-20)

- Introduce new APIs for world clock features.
- Added support for Microsoft Teams App notifications.
- Added support for querying the supported languages for the watch device.

## V1.3.1-beta.31 build20250516001 (2025-05-16)

- Introduce new APIs for AI health features.
- Modified the command parsing logic of `+ (BOOL)isDeviceSupportAppNotification:(FITCLOUDMN) appNotification` method to maintain consistency with the Android implementation. Due to existing differences between Android implementation and documentation definitions, the iOS command parsing logic has been adjusted to ensure unified behavior across platforms. The firmware will update the corresponding documentation definitions accordingly.

## V1.3.1-beta.30 build20250507001 (2025-05-07)

- Added support for Feishu App notifications.
- Added method `+ (BOOL)isDeviceSupportAppNotification:(FITCLOUDMN) appNotification` to check if the watch device supports notifications for a specific App.

## V1.3.1-beta.29 build20250430001 (2025-04-30)

- Optimized the property naming and type definitions for step data.
- Enhanced the stability of the SDK.
- Enhanced some SDK logs.

## V1.3.1-beta.28 build20250425001 (2025-04-25)

- Added flag to indicate whether the watch supports Transsion Oraimo Muslim prayer features.

## V1.3.1-beta.27 build20250424002 (2025-04-24)

- Fixed issues with the Transsion Oraimo Muslim prayer feature APIs.

## V1.3.1-beta.26 build20250424001 (2025-04-24)

- Enhanced the stability of the SDK.

## V1.3.1-beta.25 build20250419001 (2025-04-19)

- Added support for Xcode 16.3.
- Added support for configuring all switch settings at once for Transsion Oraimo Muslim prayer features.

## V1.3.1-beta.24 build20250415001 (2025-04-15)

- Introduce new APIs for the Transsion Oraimo Muslim prayer features, see `<FitCloudKit/FitCloudKit+TranssionOraimo.h>`.

## V1.3.1-beta.23 build20250412001 (2025-04-12)

- Modified APIs related to lover features.

## V1.3.1-beta.22 build20250411001 (2025-04-11)

- Added more known manufacturer identifiers.

## V1.3.1-beta.21 build20250409001 (2025-04-09)

- Added support for synchronizing `Hausa` language as watch display language.

## V1.3.1-beta.20 build20250401001 (2025-04-01)

- Modified parental controls and app usage count tracking to be independent features that do not affect each other.

## V1.3.1-beta.19 build20250331002 (2025-03-31)

- Added support for prayer reminder toggle control in Muslim prayer features.

## V1.3.1-beta.18 build20250331001 (2025-03-31)

- Enhanced some SDK logs.

## V1.3.1-beta.17 build20250329001 (2025-03-29)

- Added support for maximum byte length of AI conversation response text in watch device capabilities.

## V1.3.1-beta.16 build20250328001 (2025-03-28)

- Modified to prevent multiple initializations of FitCloudKit SDK which could lead to unpredictable results.
- Enhanced some SDK logs.

## V1.3.1-beta.15 build20250327002 (2025-03-27)

- Added API to reset app usage statistics in parental control features.
- Added definitions for Huashengda Watch App, see `<FitCloudKit/Huashengda.h>`.

## V1.3.1-beta.14 build20250327001 (2025-03-27)

- Introduced new APIs to support parental control features and functionality.
- Enhanced the stability of the SDK.

## V1.3.1-beta.13 build20250326001 (2025-03-26)

- Added support for AI watch face related features.

## V1.3.1-beta.12 build20250320002 (2025-03-20)

- Added support for switching between different AI conversation models on the watch device.
- Fixed some issues with GoMore algorithm commands.

## V1.3.1-beta.11 build20250320001 (2025-03-20)

- Added additional English comments and documentation.

## V1.3.1-beta.10 build20250315001 (2025-03-15)

- Enhanced some SDK logs.

## V1.3.1-beta.9 build20250314001 (2025-03-14)

- Added support for GoMore algorithm.

## V1.3.1-beta.8 build20250228002 (2025-02-28)

- Changed Transsion Infinix device information query API to retrieve EUID (Equipment Unique Identifier), device model and 4G capability status.
- Introduce new APIs to allow the watch device query the app-side permissions status.

## V1.3.1-beta.7 build20250228001 (2025-02-28)

- Changed the mouse start point preset start index range from 1 to 0.
- Enhanced some SDK logs.

## V1.3.1-beta.6 build20250222001 (2025-02-22)

- Introduce new APIs to query and set the mouse start point preset for the earbud case.

## V1.3.1-beta.5 build20250220001 (2025-02-20)

- Introduce the `clearTranssionInfinixWatchMenstrualCorrectedDataInfoWithCompletion:` API to clear the menstrual corrected data info for `Transsion Infinix` devices.
- Add `FITCLOUDMN_DINGTALK` definition to support DingTalk notifications.

## V1.3.1-beta.4 build20250214002 (2025-02-14)

- Introduce the `taskId` property to `FitCloudTaskModel`.

## V1.3.1-beta.3 build20250214001 (2025-02-14)

- Introduce the `allowQueryTranssionInfinixSerialNumber` flag to indicate whether supports querying EUID (Equipment Unique Identifier) for `Transsion Infinix` devices.

## V1.3.1-beta.2 build20250213001 (2025-02-13)

- Added `FITCLOUDQRCODE_MONEYRECEIVE_MOMO` and `FITCLOUDQRCODE_MONEYRECEIVE_ZALO` definitions to support Momo and Zalo payment codes.

## V1.3.1-beta.1 build20250212001 (2025-02-12)

- Introduce the `withBarometricPressure` flag to indicate whether the watch device supports displaying barometric pressure.

## V1.3.0 build20250121001 (2025-01-21)

- Release FitCloudKit V1.3.0 build20250121001.

## V1.3.0-beta.70 build20250118002 (2025-01-18)

- Enhanced the stability of the SDK.

## V1.3.0-beta.69 build20250118001 (2025-01-18)

- Add the `querySupportedWorkoutOnWatchWithCompletion:` API to query the supported workout types on the watch device.
- Add the `queryWorkoutSlotsOnWatchWithCompletion:` API to query the workout slots on the watch device.

## V1.3.0-beta.68 build20250117001 (2025-01-17)

- Add the `totalCoinsEarned` parameter to the `My Task` API.

## V1.3.0-beta.67 build20250110002 (2025-01-10)

- Rename the `FitCloudDailyGoalObject` property `caloryGoal` to `calorieGoal`.
- Enhanced the stability of the SDK.

## V1.3.0-beta.66 build20250110001 (2025-01-10)

- Fixed an issue where the API for querying female health feature support on Transsion Infinix devices was returning incorrect results.
- Enhanced the stability of the SDK.

## V1.3.0-beta.65 build20250109001 (2025-01-09)

- Enhanced the stability of the SDK.

## V1.3.0-beta.64 build20250108001 (2025-01-08)

- Fixed a potential crash issue that could occur when client apps do not integrate the FitCloudKit.bundle resource bundle.

## V1.3.0-beta.63 build20250106001 (2025-01-06)

- Changed the logic of querying the state of the GPS file on the watch device: If the validity period is less than 3 days, it is considered that the GPS file needs to be updated.

## V1.3.0-beta.62 build20250105001 (2025-01-05)

- Changed several APIs related to callbacks to the App when writing GPS files to the watch device during GPS file upgrade process.

## V1.3.0-beta.61 build20241228001 (2024-12-28)

- Added support for JPG slice transfer interval, with a minimum value of 15ms.
- Added new API to query the serial number of Transsion Infinix watches.

## V1.3.0-beta.60 build20241227001 (2024-12-27)

- Renamed several APIs related to language synchronization.

## V1.3.0-beta.59 build20241226001 (2024-12-26)

- Renamed several APIs related to GPS file operations.

## V1.3.0-beta.58 build20241225002 (2024-12-25)

- Enhanced the SDK stability.

## V1.3.0-beta.57 build20241225001 (2024-12-25)

- Modified APIs related to camera preview and map navigation snapshot.

## V1.3.0-beta.56 build20241224001 (2024-12-24)

- Introduce the API `+(void)reportDeviceMacAddressTranslateFeatureNotRegistered:(FitCloudCompletionHandler _Nullable)completion` to notify the watch device that the current MAC address is not registered with the translation service provider.

## V1.3.0-beta.55 build20241223002 (2024-12-23)

- Fixed an issue where setting favorite contacts would fail when contact names contained certain special characters.

## V1.3.0-beta.54 build20241223001 (2024-12-23)

- Filter out known invalid GPS points at the SDK layer.

## V1.3.0-beta.53 build20241220003 (2024-12-20)

- Added the original opus voice data return for LLM voice data and translation voice data.

## V1.3.0-beta.52 build20241220002 (2024-12-20)

- Optimized the translation feature related log printing.

## V1.3.0-beta.51 build20241220001 (2024-12-20)

- Optimized the handling of ending reception for LLM voice data and translation voice data to prevent repeated command sending from the watch side.

## V1.3.0-beta.50 build20241217001 (2024-12-17)

- Add the `queryOtherModulesFirmwareVersionsWithCompletion:` API to query the firmware version of other modules.

## V1.3.0-beta.49 build20241212002 (2024-12-12)

- Modified command IDs related to translation functionality.

## V1.3.0-beta.48 build20241212001 (2024-12-12)

- Fixed the command ID that notifies the app when the smartwatch enters or exits the LLM functionality.

## V1.3.0-beta.47 build20241211001 (2024-12-11)

- Restored error messages for low battery OTA failures in Bulgarian, Ukrainian and Urdu languages.

## V1.3.0-beta.46 build20241209001 (2024-12-09)

- Optimized some error return information.

## V1.3.0-beta.45 build20241207002 (2024-12-07)

- Add support for translation features.

## V1.3.0-beta.44 build20241207001 (2024-12-07)

- Add the `FITCLOUDKITERROR_CONNECTIONTIMEOUT` error definition.

## V1.3.0-beta.43 build20241205002 (2024-12-05)

- Add the `FITCLOUDEVENT_COMMAND_EXEC_TIMEOUT_NOTIFY` event to notify that the command execution timed out.

## V1.3.0-beta.42 build20241205001 (2024-12-05)

- Optimized the parsing of workout BPM data.

## V1.3.0-beta.41 build20241204003 (2024-12-04)

- Fixed the issue with reading the GPS EPO upgrade file type for ICOE.

## V1.3.0-beta.40 build20241204002 (2024-12-04)

- Optimized some error description translations.

## V1.3.0-beta.39 build20241204001 (2024-12-04)

- Optimized some error description translations.

## V1.3.0-beta.38 build20241130001 (2024-11-30)

- Optimized some error description translations.

## V1.3.0-beta.37 build20241126001 (2024-11-26)

- Support `My Task` related commands for Huashengda.
- Added `FITCLOUDMN_ZALO` notification definition.
- Change the logic for parsing the new OTA module upgrade confirmation command as an error code when the data length is 1.

## V1.3.0-beta.36 build20241123002 (2024-11-23)

- Introduce the new API `+(void)clearWatchGPSFileWithCompletion:(FitCloudCompletionHandler _Nullable)completion` to delete the GPS epo file on the watch side.

## V1.3.0-beta.35 build20241123001 (2024-11-23)

- Fixed some issues with the watch device feature flags and capability indicators.
- Optimized some error description translations.

## V1.3.0-beta.34 build20241120001 (2024-11-20)

- New OTA start command added information about the file type to be upgraded.

## V1.3.0-beta.33 build20241119001 (2024-11-19)

- Add support for watchface size 240x320 square and 184x276 square.

## V1.3.0-beta.32 build20241116001 (2024-11-16)

- Some code and comment optimizations.

## V1.3.0-beta.31 build20241107001 (2024-11-07)

- Optimize the camera live preview and the map navigation snapshot commands.

## V1.3.0-beta.30 build20241106002 (2024-11-06)

- Change the camera live preview commands to align with the watch device side.

## V1.3.0-beta.29 build20241106001 (2024-11-06)

- Rename some map navigation APIs.
- Upon reaching the destination during navigation, now allow sending the endpoint name to the watch side.

## V1.3.0-beta.28 build20241105001 (2024-11-05)

- Introduce the new APIs for handling the map navigation snapshot request from the watch side.

## V1.3.0-beta.27 build20241030001 (2024-10-30)

- Fix some issues with historical connection records, especially when users modify their phone time.

## V1.3.0-beta.26 build20241026001 (2024-10-26)

- Introduce the new APIs for toggling iPhone camera requests from the watch side.

## V1.3.0-beta.25 build20241025001 (2024-10-25)

- Introduce the new API `+(void)deleteWatchfaceWithSlotIndex:(NSInteger)slotIndex completion:(FitCloudCompletionHandler)completion` to delete the watchface with slot index on the watch side.

## V1.3.0-beta.24 build20241024005 (2024-10-24)

- Fix some issue with WPAuth commands.
- Fix some issue with SDK init option `secsConnectTimeOut`.

## V1.3.0-beta.23 build20241024004 (2024-10-24)

- Optimize some logic in the watch device connection.

## V1.3.0-beta.22 build20241024003 (2024-10-24)

- Fix some issue with Muslim prayer commands.

## V1.3.0-beta.21 build20241024002 (2024-10-24)

- Add more debug logs.

## V1.3.0-beta.20 build20241024001 (2024-10-24)

- Add SDK init option `secsConnectTimeOut`, when you initially attempt to manually connect to the peripheral, a connection timeout in seconds is applied. If this timeout is reached, a connection failure error will be returned. Subsequently, the SDK will attempt to reconnect silently.
- Rename the SDK init option `shouldAutoConnect` to `shouldAutoReconnectWhenAppLaunch`.

## V1.3.0-beta.19 build20241023003 (2024-10-23)

- Add check whether the watch device support the Muslim prayer commands.
- Add check whether the watch device support the watchface deletion commands.

## V1.3.0-beta.18 build20241023002 (2024-10-23)

- Add app location permission information for Muslim prayer kaaba data.
- Introduce the new API `+(void)deleteWatchface:(NSInteger)watchfaceNo completion:(FitCloudCompletionHandler)completion` to delete the watchface on the watch side.

## V1.3.0-beta.17 build20241023001 (2024-10-23)

- Fix some issue with parsing data synced from the watch device in some of the projects.

## V1.3.0-beta.16 build20241021001 (2024-10-21)

- Fix the automatic reconnect issue, when the app attemp to disconnect the watch device which is already disconnected but remains in the auto-connect pool.

## V1.3.0-beta.15 build20241020002 (2024-10-20)

- The workout data of elliptical machine/rowing machine supports returning data for the maximum trigger frequency and minimum trigger frequency.

## V1.3.0-beta.14 build20241020001 (2024-10-20)

- Introduce new APIs for the Muslim prayer features, including setting prayer alarm clock, providing islamic calendar events to the watch device, and configuring the kaaba data.

## V1.3.0-beta.13 build20241019002 (2024-10-19)

- Update the return values of the `FITCLOUDEVENT_WATCHSIDE_WATCHFACE_REMOVED_NOTIFY` event from the `object` parameter to the `userInfo` parameter.

## V1.3.0-beta.12 build20241019001 (2024-10-19)

- Enhance the watch device scanning process so that even after uninstalling and reinstalling the current app, the mac address of the watch device can still be obtained during scanning if the watch device was previously connected via bluetooth broadcast scanning with the current app.

## V1.3.0-beta.11 build20241014002 (2024-10-14)

- When attempting to connect to a watch device marked as unbound, a warning will be issued indicating the possibility of connection failure.

## V1.3.0-beta.10 build20241014001 (2024-10-14)

- Mark that the connection record has been unbound, instead of clearing its account binding information.

## V1.3.0-beta.9 build20241013003 (2024-10-13)

- When app launch, remove the invalid connect records which does not bind any account id.

## V1.3.0-beta.8 build20241013002 (2024-10-13)

- Add more debug logs.
- Optimize some logic in the watch device connection.

## V1.3.0-beta.7 build20241013001 (2024-10-13)

- Add more debug logs.
- Rename the `onlyDiscoverRecognizedManufacturers` property in FitCloudOption to `onlyDiscoverKnownManufacturers`.

## V1.3.0-beta.6 build20241012001 (2024-10-12)

- Add event `FITCLOUDEVENT_WATCHSIDE_WATCHFACE_REMOVED_NOTIFY` to notify that the watchface corresponding to a specific watchface Id was removed on the watch side.

## V1.3.0-beta.5 build20241011002 (2024-10-11)

- Resolved some issues with querying the information of single type health automatic monitoring settings from the watch.

## V1.3.0-beta.4 build20241011001 (2024-10-11)

- Rename the API `+(void)manualSyncDataWithOption:(FITCLOUDDATASYNCOPTION)option progress:(FitCloudDataManualSyncProgress _Nullable)progress block:(FitCloudDataManualSyncResultBlock _Nullable )block;` to `+(void)manualSyncDataWithOption:(FITCLOUDDATASYNCOPTION)option progress:(FitCloudDataManualSyncProgress _Nullable)progress block:(FitCloudDataManualSyncResultBlock _Nullable )block finished:(FitCloudDataManualSyncFinishBlock _Nullable)finished;`.
- Rename the API `+(void)manualSingleSyncDataWithOption:(FITCLOUDDATASYNCOPTION) option dataKey:(MANUALSINGLESYNCKEY)syncKey progress:(FitCloudDataManualSyncProgress _Nullable)progress block:(FitCloudDataManualSyncResultBlock _Nullable )block;` to `+(void)manualSingleSyncDataWithOption:(FITCLOUDDATASYNCOPTION) option dataKey:(MANUALSINGLESYNCKEY)syncKey progress:(FitCloudDataManualSyncProgress _Nullable)progress block:(FitCloudDataManualSyncResultBlock _Nullable )block finished:(FitCloudDataManualSyncFinishBlock _Nullable)finished;`.
- Optimize some data sync debug logs.

## V1.3.0-beta.3 build20241010002 (2024-10-10)

- Resolved some issues with workout bpmDataArray.

## V1.3.0-beta.2 build20241010001 (2024-10-10)

- Fixed the issue with setting and querying the lyrics color for the earphone case.

## V1.3.0-beta.1 build20241008001 (2024-10-08)

- Add events to notify changes of the workout status on the watch side.

## V1.2.9 build20240930001 (2024-09-30)

- Release FitCloudKit V1.2.9 build20240930001.

## V1.2.9-beta.195 build20240929001 (2024-09-29)

- Correct the lcd No.32 screen's shape from square to ellipse.

## V1.2.9-beta.194 build20240928001 (2024-09-28)

- Add error codes localization in North Korean.

## V1.2.9-beta.193 build20240926001 (2024-09-26)

- Update the `mainProjNo` and `subProjNo` property in FitCloudPeripheral and FitCloudManufacturer to return uppercase string.

## V1.2.9-beta.192 build20240924002 (2024-09-24)

- Add features to start and stop laser measurements, as well as to query the status of laser measurements.

## V1.2.9-beta.191 build20240924001 (2024-09-24)

- Add customer ID information for mapping weather types when the watch device returns its configurations. If nil, `FITCLOUDWEATHERTYPE` will be used as the weather types.

## V1.2.9-beta.190 build20240923001 (2024-09-23)

- Fixed the issue with setting and querying the lyrics color for the earphone case.

## V1.2.9-beta.189 build20240921001 (2024-09-21)

- Rename the `weathertype` property in FitCloudWeatherObject, FitCloudWeatherForecast and FitCloudHourWeatherObject to `weatherType`, and change its type from `WEATHERTYPE` to `Byte`.
  Now, allow different customers to use their own weather types. And our app will utilize `FITCLOUDWEATHERTYPE` as weather types.

## V1.2.9-beta.188 build20240920005 (2024-09-20)

- Add options to discover all Bluetooth devices, including those from unknown manufacturers.

## V1.2.9-beta.187 build20240920004 (2024-09-20)

- Optimize the timing for sending the `FITCLOUDEVENT_PERIPHERAL_WRITECHARACTERISTIC_READY_NOTIFIY` event.

## V1.2.9-beta.186 build20240920003 (2024-09-20)

- Add more debug logs.

## V1.2.9-beta.185 build20240920002 (2024-09-20)

- Optimize the discovering priority of Bluetooth characteristics.

## V1.2.9-beta.184 build20240920001 (2024-09-20)

- Adjust the internal timing of automatic binding and login command calls within the SDK after the watch device is connected.
- Optimize the processing of the random code when binding the watch device.

## V1.2.9-beta.183 build20240918002 (2024-09-18)

- Resolved some issues with workout bpmDataArray.

## V1.2.9-beta.182 build20240918001 (2024-09-18)

- Add the `formatedProjNo`, `formatedFirmwareVersion`, `uiVersion`, `screenResolution` and `screenShape` property for FitCloudKitConnectRecord.
- Introduce the API `+(FITCLOUDWATCHCONNECTIONFLAG) connectionFlag;` to indicate whether the current connection is established when the watch device is bound or in the process of reconnecting.

## V1.2.9-beta.181 build20240914001 (2024-09-14)

- Add the `mainProjNo` and `subProjNo` property for FitCloudPeripheral and FitCloudManufacturer.

## V1.2.9-beta.180 build20240913003 (2024-09-13)

- Add WPAuth bridge data features for authenticating WeChat Pay on the watch device.

## V1.2.9-beta.179 build20240913002 (2024-09-13)

- Resolve the issue of incorrect response to obtaining independent settings commands for health periodic monitoring.

## V1.2.9-beta.178 build20240913001 (2024-09-13)

- If the alarm clock label length exceeds 32 bytes, the SDK will automatically truncate it to meet the length limit.

## V1.2.9-beta.177 build20240911001 (2024-09-11)

- When you invoke `+(void)connectAndBind:(CBPeripheral * _Nonnull )peripheral userId:(NSString* _Nonnull)userId randomCode:(NSString* _Nullable)randomCode btMode:(BOOL)btMode;` to connect and bind the watch device, if you have previously connected the watch device, the SDK will remove this historical connection record first.

## V1.2.9-beta.176 build20240910001 (2024-09-10)

- Introduce the API `+(void)connectAndBind:(CBPeripheral * _Nonnull )peripheral userId:(NSString* _Nonnull)userId randomCode:(NSString* _Nullable)randomCode btMode:(BOOL)btMode;` to allow the owner app connect and bind the watch device with just one API call.
- Rename the `time` property in FitCloudKitConnectRecord to `latestConnectTime` and the `bindTime` property to `userBindTime`.

## V1.2.9-beta.175 build20240909001 (2024-09-09)

- Resolved some issues with connections when switching between multiple devices.
- The watch face size supports 360x360 square and 296x240 square.

## V1.2.9-beta.174 build20240904002 (2024-09-04)

- Fixed crash issue when querying historical average resting heart rate in days.

## V1.2.9-beta.173 build20240904001 (2024-09-04)

- Fixed some logging print errors.

## V1.2.9-beta.172 build20240830002 (2024-08-30)

- Add callbacks to notify the app when the smartwatch enters or exits the LLM functionality.

## V1.2.9-beta.171 build20240830001 (2024-08-30)

- The exercise heart rate data is provided in a separate data list. Now `hrExcercise` has been removed from old item data model.

## V1.2.9-beta.170 build20240829001 (2024-08-29)

- Store the MAC address within `FitCloudKitConnectRecord`.
- Introduce the event `FITCLOUDEVENT_WATCHSIDE_TERMINATED_THE_MEASUREMENT_INITIALIZED_BY_THE_APPSIDE_NOTIFY` to signal that the watch side has manually terminated the measurement initialized by the app side.
