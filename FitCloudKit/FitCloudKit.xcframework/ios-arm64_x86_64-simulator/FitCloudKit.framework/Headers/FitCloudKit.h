//
//  FitCloudKit.h
//  FitCloudKit
//
//  Created by pcjbird on 2018/4/28.
//  Copyright © 2018 年 Zero Status. All rights reserved.
//
//  框架名称:FitCloudKit.xcframework
//  框架功能:The iOS framework for FitCloudPro smartwatches, encapsulating core functionalities such as device communication.
//          FitCloudPro 智能手表 iOS 框架，封装了与手表设备通信等核心功能。
//
//  构建版本：
//      pcjbird    2026-12-25  Version:1.3.3-beta.24 Build:20261225001

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <CoreBluetooth/CoreBluetooth.h>
#import <FitCloudKit/FitCloudSecureCoding.h>
#import <FitCloudKit/FitCloudNotificationApps.h>
#import <FitCloudKit/FitCloudDataModels.h>
#import <FitCloudKit/FitCloudEvent.h>
#import <FitCloudKit/FitCloudCallback.h>
#import <FitCloudKit/FitCloudOption.h>
#import <FitCloudKit/FitCloudCancellable.h>
#import <FitCloudKit/FitCloudKitConnectRecord.h>
#import <FitCloudKit/SmartWatchOperation.h>
#import <FitCloudKit/SmartWatchOperation+Private.h>
#import <FitCloudKit/SmartWatchBackgroundOperationQueue.h>

NS_ASSUME_NONNULL_BEGIN

/// FitCloudPro Ble Watch SDK
@interface FitCloudKit : NSObject

#pragma mark Version

/// SDK version
/// - Returns:
/// SDK version
+ (NSString *)sdkVersion;

/// SDK build version
/// - Returns:
/// SDK build version
+ (NSString *)sdkBuild;

/// SDK release date
/// - Returns:
/// SDK release date
+ (NSString *)sdkReleaseDate;

#pragma mark Initialize/Scan/Connect

/// Initialize the SDK
/// - Parameters:
///   - option: initialize option, if nil will use the default option.
///   - callback: the sdk callback handler
/// - Returns:
///  Whether the SDK is initialized successfully
+ (BOOL)initWithOption:(FitCloudOption *_Nullable)option callback:(id<FitCloudCallback> _Nullable)callback;

/// Scan for watch devices or other discoverable devices known to the SDK.
+ (void)startScan;

/// Stop scan for watch devices or other discoverable devices known to the SDK.
+ (void)stopScan;

/// Resolves a peripheral discovered by your own scanning into a connectable peripheral compatible with the SDK.
/// - Parameters:
///   - peripheral: The peripheral you discovered through custom scanning
///   - completion: Called with the resolution result
///     - success: YES if the peripheral was successfully resolved
///     - error: Non-nil if resolution failed
///     - connectablePeripheral: The SDK-compatible peripheral, nil on failure
+ (void)resolveConnectablePeripheralFrom:(CBPeripheral *_Nonnull)peripheral
                              completion:(void (^_Nullable)(BOOL success,
                                                            NSError *_Nullable error,
                                                            CBPeripheral *_Nullable connectablePeripheral))completion;

/// Establishes a connection to the specified watch device or other discoverable devices known to the SDK.
/// - Parameters:
///   - peripheral: The target device to connect.
///
/// >Important: The peripheral must first be discovered by the SDK or resolved through the SDK before it can be connected.
+ (void)connect:(CBPeripheral *_Nonnull)peripheral;

/// Establishes a connection to the specified watch device or other discoverable devices known to the SDK
/// with optional classic Bluetooth (BT) connection.
/// - Parameters:
///   - peripheral: The target device to connect.
///   - withClassicBT: Whether to simultaneously connect classic Bluetooth (BT) using one-key dual connection.
///
/// >Important: The peripheral must first be discovered by the SDK or resolved through the SDK before it can be connected.
+ (void)connect:(CBPeripheral *_Nonnull)peripheral withClassicBT:(BOOL)withClassicBT;

/// Establishes a connection to the specified watch device or other discoverable devices known to the SDK
/// and binds it to the specified user account.
/// - Parameters:
///   - peripheral: The target device to connect.
///   - userId: The user ID for binding
///   - randomCode: Optional random code for binding (only used in some projects, pass nil if not needed)
///   - withClassicBT: Whether to simultaneously connect classic Bluetooth (BT) using one-key dual connection.
///
/// >Important: The peripheral must first be discovered by the SDK or resolved through the SDK before it can be connected.
+ (void)connectAndBind:(CBPeripheral *_Nonnull)peripheral
                userId:(NSString *_Nonnull)userId
            randomCode:(NSString *_Nullable)randomCode
         withClassicBT:(BOOL)withClassicBT;

/// Try to reconnect a historical connected device
/// - Parameters:
///   - device: the historical connected device
///
/// >Warning: Please do not attempt to reconnect a device which has already been unbound.
+ (void)tryReconnect:(FitCloudKitConnectRecord *_Nonnull)device;

/// Disconnect the current connected device
///
/// This method also disables automatic reconnection for the current device.
/// If no device is once connected, the method has no effect.
+ (void)disconnect;

/// Disconnects the currently connected device and re-initiates the login process
/// using the previously authenticated user ID.
///
/// This method is typically invoked as a recovery action when an error occurs
/// during the automatic login process.
+ (void)restartSession;

/// Ignore the currently connected but unbound/binding-failed device
/// - Parameters:
///   - silent: Pass YES to suppress related SDK log output
+ (void)ignoreConnectedDevice:(BOOL)silent;

/// Cancel the auto reconnecting device
+ (void)cancelAutoReconnectingDevice;

#pragma mark Attempts to display the system Bluetooth power alert if possible

/// Attempts to display the system Bluetooth power alert if possible.
///
/// This method only works when the app has Bluetooth permission granted,
/// but the system Bluetooth is currently turned off.
/// It has no effect if Bluetooth permission is denied.
///
/// >Important: This method should be called on the main thread.
+ (void)showBluetoothPowerAlertIfPossible;

#pragma mark List of discovered devices

/// Returns the list of Bluetooth devices discovered by the SDK.
/// - Returns: An array of `FitCloudPeripheral` objects representing the discovered devices.
+ (NSArray<FitCloudPeripheral *> *_Nonnull)discoveredDevices;

#pragma mark Bluetooth central device state

/// Bluetooth central device state
+ (FITCLOUDBLECENTRALSTATE)bleState;

#pragma mark Check if device is connected

/// Indicates whether the Bluetooth connection is currently established.
+ (BOOL)isConnected;

#pragma mark Check if device is connecting

/// Indicates whether a connection attempt is currently in progress.
+ (BOOL)isConnecting;

#pragma mark Check if device is ready

/// Indicates whether the Bluetooth peripheral device is initialized/ready (whether operations with the Bluetooth peripheral can be performed).
+ (BOOL)isDeviceReady;

#pragma mark Check if device prepare work is finished

/// Indicates whether the post-connection device preparation is complete.
+ (BOOL)isDevicePrepareWorkFinished;

#pragma mark Check if device is idle

/// Indicates whether the device is initialized, ready, and idle—i.e., whether it can accept new operations.
+ (BOOL)isDeviceIdle;

#pragma mark Check if sync data is now allowed

/// Indicates whether manual synchronization of exercise and health data is currently permitted.
+ (BOOL)canSyncDataNow;

#pragma mark User binding status

/// User binding status
+ (FITCLOUDUSERBINDSTATUS)userBindStatus;

#pragma mark Connection flag

/// Connection flag
+ (FITCLOUDWATCHCONNECTIONFLAG)connectionFlag;

#pragma mark Watch device MAC address

/// Watch device MAC address
+ (NSString *_Nullable)macAddr;

#pragma mark Firmware Version

/// Full firmware version of the watch in format XXXX.XXXX.XXX (Project.Patch.Firmware)
/// - Returns:
/// Full firmware version string, e.g. "51B2.0000.108"
+ (NSString *_Nullable)firmwareFullVersion;

/// Short firmware version of the watch in format X.XX
/// - Returns:
/// Short firmware version string, e.g. "1.08"
+ (NSString *_Nullable)firmwareShortVersion;

#pragma mark GPS Firmware Version

/// GPS Firmware Version
+ (NSString *_Nullable)gpsFirmwareVersion;

#pragma mark 4G Modem Firmware Version

/// 4G Modem Firmware Version
+ (NSString *_Nullable)modem4gFirmwareVersion;

#pragma mark Current configuration information of the watch

/// Current configuration information of the watch
+ (FitCloudAllConfigObject *_Nullable)allConfig;

#pragma mark Current battery information of the watch

/// Current battery information of the watch
+ (FitCloudBatteryInfoObject *_Nullable)batteryInfo;

#pragma mark Watch alarm list

/// Watch alarm list
+ (NSArray<FitCloudAlarmObject *> *_Nullable)alarmlist;

#pragma mark Watch schedule list

/// Watch schedule list
+ (NSArray<FitCloudScheduleObject *> *_Nullable)schedulelist;

/// Watch V2 schedule list
+ (NSArray<FitCloudScheduleV2Object *> *_Nullable)scheduleV2List;

#pragma mark Watch favorite contacts list

/// Watch favorite contacts list
+ (NSArray<FitCloudContactObject *> *_Nullable)favoriteContacts;

#pragma mark Watch habit formation list

/// Watch habit formation list
+ (NSArray<FitCloudHabitObject *> *_Nullable)habits;

#pragma mark Watch medal list

/// Watch medal list
+ (NSArray<FitCloudMedal *> *_Nullable)medals;

#pragma mark Last connected watch information

/// Last connected watch information
+ (FitCloudKitConnectRecord *_Nullable)lastConnectPeripheral;

#pragma mark Watch connection history

/// Watch connection history
+ (NSArray<FitCloudKitConnectRecord *> *_Nonnull)historyPeripherals;

#pragma mark Delete watch connection history

/// Delete watch connection history
/// - Parameters:
///   - uuid: peripheral uuid
+ (void)removePeripheralHistoryWithUUID:(NSString *_Nonnull)uuid;

#pragma mark Clear watch connection history

/// Clear watch connection history
+ (void)clearPeripheralHistory;

#pragma mark Specified AdFlash AI Agent

/// Gets the specified AdFlash AI agent type
/// - Returns: The AdFlash AI agent type that is currently specified for use with the watch
///
/// This method returns the AI agent type that is currently specified for AdFlash functionality.
/// The agent type determines how AdFlash AI features are handled on the watch.
+ (FITCLOUDADFLASHAIAGENT)specifiedAdFlashAiAgent;

@end

/// FitCloud Upgrade Module
@interface FitCloudKit (Upgrade)

#pragma mark Checks if the device is currently in DFU mode

/// Checks if the device is currently in DFU mode
/// - Returns: A boolean value indicating whether the device is in DFU mode
+ (BOOL)isCurrentDFUMode;

#pragma mark DFU Peripheral

/// Gets the DFU peripheral. Only valid when in DFU mode and connected.
/// - Returns: The DFU peripheral if available, otherwise nil
+ (CBPeripheral *_Nullable)dfuPeripheral;

#pragma mark Direct DFU Peripheral

/// Gets the direct DFU peripheral for clients who need direct DFU upgrade without entering DFU mode. Only valid when connected.
/// - Returns: The direct DFU peripheral if available, otherwise nil
+ (CBPeripheral *_Nullable)directDFUPeripheral;

#pragma mark Chip Vendor

/// Gets the current chip vendor
/// - Returns: The chip vendor type
+ (FITCLOUDCHIPVENDOR)chipVendor;

#pragma mark Soc Platform Series

/// Gets the current SoC platform series
/// - Returns: The SoC platform series
+ (FitCloudSoCPlatformSeries)socPlatformSeries;

#pragma mark Enter DFU Mode

/// Prepares to enter firmware upgrade (DFU) mode
/// - Parameter block: A completion handler called when the operation completes
+ (void)enterDFUModeWithBlock:(FitCloudEnterDFUModeResultBlock _Nullable)block;

#pragma mark Exit DFU Mode

/// Exits firmware upgrade (DFU) mode
/// - Parameter block: A completion handler called when the operation completes
+ (void)exitDFUModeWithBlock:(FitCloudExitDFUModeResultBlock _Nullable)block;

#pragma mark Device Feature Support

/// Checks if the device supports a specific feature
/// - Parameters:
/// - feature: The feature to check for support
/// - Returns: A boolean value indicating whether the feature is supported
+ (BOOL)isDeviceSupportFeature:(FITCLOUDDEVICEFEATURE)feature;

#pragma mark Notification App Support

/// Checks if the device supports a specific notification app
/// - Parameters:
/// - app: The notification app to check for support
/// - Returns: A boolean value indicating whether the notification app is supported
+ (BOOL)isDeviceSupportNotificationApp:(FitCloudNotificationApp)app;
@end

/// FitCloud Setting Module
@interface FitCloudKit (Setting)

#pragma mark Sync System Time

/// Synchronizes the watch time with the system time
/// - Parameters:
///   - completion: The completion handler called when the sync completes
+ (void)syncSystemTimeWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Sync Specific Time

/// Synchronizes a specific time to the watch
/// - Parameters:
///   - time: The time to sync
///   - completion: The completion handler called when the sync completes
+ (void)syncTimeToWatch:(NSDate *)time completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Sync Weather

/// Synchronizes weather information to the watch
/// - Parameters:
///   - weather: The weather information
///   - completion: The completion handler called when the sync completes
+ (void)syncWeather:(FitCloudWeatherObject *_Nonnull)weather completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Set 24-Hour Weather

/// Sets 24-hour weather forecast information
/// - Parameters:
///   - weathers: Array of hourly weather forecasts, ordered sequentially from the specified timestamp
///   - timestamp: The starting timestamp
///   - completion: The completion handler called when the operation completes
+ (void)set24HoursWeather:(NSArray<FitCloudHourWeatherObject *> *_Nonnull)weathers
                timestamp:(NSDate *_Nonnull)timestamp
               completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Send future hourly weathers

/// Sends future hourly weather forecasts to the watch.
///
/// Use this method to push upcoming hourly weather data to the watch.
///
/// - Parameters:
///   - hourlyWeathers: An array of ``FitCloudHourlyWeatherModel`` objects representing the next hours’ weather conditions.
///   - completion: A ``FitCloudCompletionHandler`` called when the transfer finishes. The handler’s `success` flag indicates whether the watch acknowledged the data.
+ (void)sendFutureHourlyWeathers:(NSArray<FitCloudHourlyWeatherModel *> *_Nonnull)hourlyWeathers
                      completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Send alarm clock list to the watch device

/// Send alarm clock list to the  watch device
/// - Parameters:
///   - alarmClockArray: The alarm clock list
///   - completion: The completion handler called when the sync completes
+ (void)sendAlarmClockArray:(NSArray<FitCloudAlarmObject *> *_Nullable)alarmClockArray
                 completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Fetch Alarm Clock list on Watch

/// Fetch Alarm Clock list on Watch
/// - Parameters:
///   - completion: The completion handler called with the alarm clock list
///     - success: whether fetch succeed
///     - alarmClockArray: alarm clock list
///     - error: error information
+ (void)fetchAlarmClockWithCompletion:(FitCloudAlarmClockFetchCompletion _Nullable)completion;

#pragma mark Set Allow Watch Schedule Settings

/// Sets whether the watch is allowed to configure schedules
/// - Parameters:
///   - allow: Whether to allow watch schedule settings
///   - block: The completion handler called when the operation completes
+ (void)setAllowWatchScheduleSettings:(BOOL)allow completion:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Set Schedules

/// Synchronizes the schedule list from phone to watch
/// - Parameters:
///   - schedules: The array of schedules
///   - block: The completion handler called when the sync completes
+ (void)setSchedules:(NSArray<FitCloudScheduleObject *> *_Nullable)schedules
               block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Schedules

/// Retrieves the schedule list from the watch
/// - Parameters:
///   - block: The completion handler called with the schedule list
+ (void)getSchedulesWithBlock:(FitCloudSchedulesResultBlock _Nullable)block;

#pragma mark Set V2 Schedules

/// Synchronizes the V2 schedule list from phone to watch.
/// The device must report a value greater than zero for
/// `FITCLOUDDEVICECAPACITY_SCHEDULEV2COUNT`.
/// - Parameters:
///   - schedules: The V2 schedules. Pass an empty array or nil to clear the list.
///   - block: The completion handler called when the sync completes.
+ (void)setSchedulesV2:(NSArray<FitCloudScheduleV2Object *> *_Nullable)schedules
                 block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get V2 Schedules

/// Retrieves the V2 schedule list from the watch.
/// - Parameter block: The completion handler called with the V2 schedule list.
+ (void)getSchedulesV2WithBlock:(FitCloudSchedulesV2ResultBlock _Nullable)block;

#pragma mark Snd Tasks

/// Synchronizes the task list from phone to watch
/// - Parameters:
///   - tasks: The array of tasks
///   - totalTaskCount: The total tasks, now you can send tasks in multiple batches, as a result, here `totalTaskCount` means all the task count you have arranged, not means the task count sent this time
///   - totalCoinsEarned: The total coins earned
///   - completion: The completion handler called when the sync completes
+ (void)sendTasks:(NSArray<FitCloudTaskModel *> *_Nullable)tasks
      totalTaskCount:(NSUInteger)totalTaskCount
    totalCoinsEarned:(NSUInteger)totalCoinsEarned
          completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Query Tasks

/// Retrieves the task list from the watch
/// - Parameters:
///   - completion: The completion handler called with the task list
+ (void)queryTasksWithCompletion:(FitCloudTaskQueryCompletion _Nullable)completion;

#pragma mark Redeem Task Rewards

/// Redeems task rewards on the watch
/// - Parameters:
///   - completion: The completion handler called when the operation completes
+ (void)redeemTaskRewardWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Set Favorite Contacts

/// Synchronizes the favorite contacts list from phone to watch
/// - Parameters:
///   - contacts: The array of favorite contacts
///   - block: The completion handler called when the sync completes
+ (void)setFavContacts:(NSArray<FitCloudContactObject *> *_Nullable)contacts
                 block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Favorite Contacts

/// Retrieves the favorite contacts list from the watch
/// - Parameters:
///   - block: The completion handler called with the contacts list
+ (void)getFavContactsWithBlock:(FitCloudFavContactsResultBlock _Nullable)block;

#pragma mark Set Emergency Contacts

/// Sets emergency contacts on the watch
/// - Parameters:
///   - contacts: The array of emergency contacts
///   - on: Whether to enable emergency contacts
///   - completion: The completion handler called when the operation completes
+ (void)setEmergencyContacts:(NSArray<FitCloudEmergencyContactObject *> *_Nullable)contacts
                          on:(BOOL)on
                  completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Get Emergency Contacts

/// Retrieves emergency contacts from the watch
/// - Parameters:
///   - completion: The completion handler called with the emergency contacts
+ (void)queryEmergencyContactsWithCompletion:(FitCloudEmergencyContactsQueryCompletion _Nullable)completion;

#pragma mark Set Habits

/// Synchronizes the habit list from phone to watch
/// - Parameters:
///   - habits: The array of habits
///   - block: The completion handler called when the sync completes
+ (void)setHabits:(NSArray<FitCloudHabitObject *> *_Nullable)habits block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Habits

/// Retrieves the habit list from the watch
/// - Parameters:
///   - block: The completion handler called with the habit list
+ (void)getHabitsWithBlock:(FitCloudHabitsResultBlock _Nullable)block;

#pragma mark Set User Profile

/// Sets the user profile.
///
/// If `FitCloudOption.autoCorrectUserProfile` is enabled, unreasonable profile values are automatically corrected before being sent to the watch device.
/// - Parameters:
///   - profile: The user profile
///   - block: The completion handler called when the operation completes
+ (void)setUserProfile:(FitCloudUserProfileObject *_Nonnull)profile block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Set Custom Labels

/// Sets custom labels
/// - Parameters:
///   - labels: The custom labels
///   - block: The completion handler called when the operation completes
+ (void)setCustomLabels:(FitCloudCustomLabelsObject *_Nonnull)labels block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Set Daily Goals

/// Sets daily fitness goals
/// - Parameters:
///   - stepcount: Step count goal in steps
///   - distance: Distance goal in centimeters
///   - calorie: Calorie goal in calories
///   - duration: Exercise duration goal in minutes
///   - timestamp: Timestamp (defaults to current time if nil)
///   - block: The completion handler called when the operation completes
+ (void)setDailyGoalWithStepCount:(UInt32)stepcount
                         distance:(UInt32)distance
                          calorie:(UInt32)calorie
                         duration:(UInt16)duration
                        timestamp:(NSDate *_Nullable)timestamp
                            block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Daily Goals

/// Retrieves daily fitness goals
/// - Parameters:
///   - block: The completion handler called with the daily goals
+ (void)getDailyGoalWithBlock:(FitCloudDailyGoalResultBlock _Nullable)block;

#pragma mark Get Firmware Version

/// Retrieves the watch's firmware and hardware version information
/// - Parameters:
///   - block: The completion handler called with the version information
+ (void)getFirmwareVersionWithBlock:(FitCloudFirmwareVersionResultBlock _Nullable)block;

#pragma mark Set Enabled Notification Apps

/// Sets the enabled notification apps
/// - Parameters:
///   - apps: The set of enabled notification apps
///   - completion: The completion handler called when the operation completes
///     - succeed: Whether the operation was successful
///     - error: Any error that occurred
+ (void)setEnabledNotificationApps:(NSSet<FitCloudNotificationApp> *)apps
                        completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Get Enabled Notification Apps

/// Retrieves the enabled notification apps
/// - Parameters:
///   - completion: The completion handler called with the set of enabled notification apps
///     - succeed: Whether the operation was successful
///     - apps: The set of enabled notification apps
///     - error: Any error that occurred
+ (void)getEnabledNotificationAppsWithCompletion:(void (^_Nullable)(BOOL succeed,
                                                                    NSSet<FitCloudNotificationApp> *_Nullable apps,
                                                                    NSError *_Nullable error))completion;

#pragma mark Set Screen Display

/// Configures display settings for all watch face features
/// - Parameters:
///   - display: The screen display settings
///   - block: The completion handler called when the operation completes
+ (void)setScreenDisplay:(FITCLOUDSCREENDISPLAY)display block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Screen Display

/// Retrieves display settings for all watch face features
/// - Parameters:
///   - block: The completion handler called with the display settings
+ (void)getScreenDisplaySettingWithBlock:(FitCloudSDSettingResultBlock _Nullable)block;

#pragma mark Set Watch Preferences

/// Sets watch preferences
/// - Parameters:
///   - prefer: The watch preferences
///   - block: The completion handler called when the operation completes
+ (void)setFitCloudPrefer:(FITCLOUDPREFER)prefer block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Watch Preferences

/// Retrieves watch preferences
/// - Parameters:
///   - block: The completion handler called with the preferences
+ (void)getFitCloudPreferWithBlock:(FitCloudPreferResultBlock _Nullable)block;

#pragma mark Get Battery Info

/// Retrieves battery level and charging status information
/// - Parameters:
///   - block: The completion handler called with the battery information
+ (void)getBatteryInfoWithBlock:(FitCloudBatteryInfoResultBlock _Nullable)block;

#pragma mark Request Battery Update

/// Requests a battery information update if the device is idle
+ (void)requestUpdateBatteryInfoIfIdle;

#pragma mark Set Health Monitoring

/// Configures health timing monitor settings
/// - Parameters:
///   - htmSetting: The health timing monitor settings
///   - block: The completion handler called when the operation completes
+ (void)setHealthTimingMonitor:(FitCloudHTMObject *_Nonnull)htmSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Health Monitoring

/// Retrieves health timing monitor settings
/// - Parameters:
///   - block: The completion handler called with the monitor settings
+ (void)getHealthTimingMonitorSettingWithBlock:(FitCloudHealthTimingMonitorResultBlock _Nullable)block;

#pragma mark Set Individual Health Monitoring

/// Configures individual health timing monitor settings
/// - Parameters:
///   - htmSingleSettings: Array of individual monitor settings
///   - completion: The completion handler called when the operation completes
+ (void)setSingleHealthTimingMonitoring:(NSArray<FitCloudHTMSingleObject *> *)htmSingleSettings
                             completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Get Individual Health Monitoring

/// Retrieves individual health timing monitor settings
/// - Parameters:
///   - completion: The completion handler called with the individual monitor settings
+ (void)getSingleHealthTimingMonitoringSettingsWithCompletion:
    (FitCloudHealthTimingMonitoringSingleSettingsResultBlock _Nullable)completion;

#pragma mark HRV Monitoring

/// Configures HRV timing monitor settings
/// - Parameters:
///   - monitorConfig: The HRV timing monitor settings
///   - completion: The completion handler called when the operation completes
+ (void)setHRVTimingMonitor:(FitCloudHRVMonitorConfigModel *_Nonnull)monitorConfig
                 completion:(FitCloudCompletionHandler _Nullable)completion;

/// Retrieves HRV timing monitor settings
/// - Parameters:
///   - completion: The completion handler called with the monitor settings
///     - error: The error object if the operation fails
///     - monitorConfig: The HRV timing monitor settings
///     - success: Whether the operation was successful
+ (void)queryHRVTimingMonitorSettingWithCompletion:
    (void (^_Nullable)(BOOL success, FitCloudHRVMonitorConfigModel *_Nullable monitorConfig, NSError *_Nullable error))
        completion;

/// Retrieves daily HRV data
/// - Parameters:
///   - completion: The completion handler called with the daily HRV data
///     - error: The error object if the operation fails
///     - dailyHRVDataArray: The daily HRV data array
///     - success: Whether the operation was successful
+ (void)fetchDailyHRVDataWithCompletion:
    (void (^_Nullable)(BOOL success,
                       NSArray<FitCloudDailyHRVDataModel *> *_Nullable dailyHRVDataArray,
                       NSError *_Nullable error))completion;

#pragma mark Set Sedentary Reminder

/// Configures sedentary reminder settings
/// - Parameters:
///   - lsrSetting: The sedentary reminder settings
///   - block: The completion handler called when the operation completes
+ (void)setSedentaryRemind:(FitCloudLSRObject *_Nonnull)lsrSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Sedentary Reminder

/// Retrieves sedentary reminder settings
/// - Parameters:
///   - block: The completion handler called with the reminder settings
+ (void)getSedentaryRemindSettingWithBlock:(FitCloudLongSitRemindResultBlock _Nullable)block;

#pragma mark Set Drink Reminder

/// Configures drink reminder settings
/// - Parameters:
///   - drSetting: The drink reminder settings
///   - block: The completion handler called when the operation completes
+ (void)setDrinkRemind:(FitCloudDRObject *_Nonnull)drSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Drink Reminder

/// Retrieves drink reminder settings
/// - Parameters:
///   - block: The completion handler called with the reminder settings
+ (void)getDrinkRemindSettingWithBlock:(FitCloudDrinkRemindResultBlock _Nullable)block;

#pragma mark Set Personalized Reminder

/// Sets a personalized reminder, replacing any existing reminder with the same ID
/// - Parameters:
///   - remind: The personalized reminder
///   - completion: The completion handler called when the operation completes
+ (void)setPersonalizedRemind:(FitCloudPersonalizedReminderObject *_Nonnull)remind
                   completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Query Personalized Reminders

/// Retrieves all personalized reminders
/// - Parameters:
///   - completion: The completion handler called with the reminders array
+ (void)queryPersonalizedRemindersWithCompletion:(FitCloudPersonalizedRemindersQueryCompletion _Nullable)completion;

#pragma mark Remove Personalized Reminders

/// Removes personalized reminders by their IDs
/// - Parameters:
///   - idArray: Array of reminder IDs to remove
///   - completion: The completion handler called when the operation completes
+ (void)removePersonalizedRemindersWithIdArray:(NSArray<NSNumber *> *_Nonnull)idArray
                                    completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Set Protection Reminder

/// Configures protection reminder settings
/// - Parameters:
///   - prSetting: The protection reminder settings
///   - block: The completion handler called when the operation completes
+ (void)setProtectionRemind:(FitCloudPRObject *_Nonnull)prSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Protection Reminder

/// Retrieves protection reminder settings
/// - Parameters:
///   - block: The completion handler called with the reminder settings
+ (void)getProtectionRemindSettingWithBlock:(FitCloudProtectionRemindResultBlock _Nullable)block;

#pragma mark Set Hand Wash Reminder

/// Configures hand wash reminder settings
/// - Parameters:
///   - hwrSetting: The hand wash reminder settings
///   - block: The completion handler called when the operation completes
+ (void)setHandWashRemind:(FitCloudHandWashRemindObject *_Nonnull)hwrSetting
                    block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Hand Wash Reminder

/// Retrieves hand wash reminder settings
/// - Parameters:
///   - block: The completion handler called with the reminder settings
+ (void)getHandWashRemindSettingWithBlock:(FitCloudHandWashRemindResultBlock _Nullable)block;

#pragma mark Set Wrist Wake Up

/// Configures wrist wake up settings
/// - Parameters:
///   - wwuSetting: The wrist wake up settings
///   - block: The completion handler called when the operation completes
+ (void)setWristWakeUp:(FitCloudWWUObject *_Nonnull)wwuSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Wrist Wake Up

/// Retrieves wrist wake up settings
/// - Parameters:
///   - block: The completion handler called with the wake up settings
+ (void)getWristWakeUpSettingWithBlock:(FitCloudWristWakeUpResultBlock _Nullable)block;

#pragma mark Set Blood Pressure Reference

/// Configures blood pressure reference settings
/// - Parameters:
///   - bprSetting: The blood pressure reference settings
///   - block: The completion handler called when the operation completes
+ (void)setBloodPressureRefer:(FitCloudBPRObject *_Nonnull)bprSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Blood Pressure Reference

/// Retrieves blood pressure reference settings
/// - Parameters:
///   - block: The completion handler called with the reference settings
+ (void)getBloodPressureReferSettingWithBlock:(FitCloudBloodPressureReferResultBlock _Nullable)block;

#pragma mark Set Heart Rate Alarm

/// Configures heart rate alarm settings
/// - Parameters:
///   - hrAlarmSetting: The heart rate alarm settings
///   - block: The completion handler called when the operation completes
+ (void)setHRAlarm:(FitCloudHRAlarmObject *_Nonnull)hrAlarmSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Heart Rate Alarm

/// Retrieves heart rate alarm settings
/// - Parameters:
///   - block: The completion handler called with the alarm settings
+ (void)getHRAlarmSettingWithBlock:(FitCloudHRAlarmResultBlock _Nullable)block;

#pragma mark Set Blood Pressure Alarm

/// Configures blood pressure alarm settings
/// - Parameters:
///   - bpAlarmSetting: The blood pressure alarm settings
///   - block: The completion handler called when the operation completes
+ (void)setBPAlarm:(FitCloudBPAlarmObject *_Nonnull)bpAlarmSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Blood Pressure Alarm

/// Retrieves blood pressure alarm settings
/// - Parameters:
///   - block: The completion handler called with the alarm settings
+ (void)getBPAlarmSettingWithBlock:(FitCloudBPAlarmResultBlock _Nullable)block;

#pragma mark Set Do Not Disturb

/// Configures Do Not Disturb mode settings
/// - Parameters:
///   - dndSetting: The Do Not Disturb settings
///   - block: The completion handler called when the operation completes
+ (void)setDND:(FitCloudDNDSetting *_Nonnull)dndSetting block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Do Not Disturb

/// Retrieves Do Not Disturb mode settings
/// - Parameters:
///   - block: The completion handler called with the DND settings
+ (void)getDNDSettingWithBlock:(FitCloudDNDSettingResultBlock _Nullable)block;

#pragma mark Set Power Saving

/// Configures power saving mode settings
/// - Parameters:
///   - settings: The power saving settings
///   - block: The completion handler called when the operation completes
+ (void)setPowerSavingSettings:(FitCloudPowerSavingSetting *_Nonnull)settings
                         block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Power Saving

/// Retrieves power saving mode settings
/// - Parameters:
///   - block: The completion handler called with the power saving settings
+ (void)getPowerSavingSettingWithBlock:(FitCloudPowerSavingSettingResultBlock _Nullable)block;

#pragma mark Get Watch UI Information

/// Retrieves watch UI information
/// - Parameters:
///   - block: The completion handler called with the UI information
+ (void)getWatchUIInformationWithBlock:(FitCloudWatchUIInfoResultBlock _Nullable)block;

#pragma mark Get Watch Face UI Information

/// Retrieves watch face UI information
/// - Parameters:
///   - block: The completion handler called with the watch face UI information
+ (void)getWatchfaceUIInformationWithBlock:(FitCloudWatchfaceUIInfoResultBlock _Nullable)block;

/// Fetch the count of watchface slots capable of installing cloud or custom watchfaces
/// - Parameters:
///   - completion: The completion handler
///     - success: Whether the query succeeded
///     - slotCount: Total count of installable slots
///     - slotIndexArray: Array of slot indices that can install a cloud or custom watchface
///     - error: Error details if the operation failed
+ (void)fetchInstallableWatchfaceSlotCountWithCompletion:
    (void (^_Nullable)(BOOL success,
                       NSNumber *_Nullable slotCount,
                       NSArray<NSNumber *> *_Nullable slotIndexArray,
                       NSError *_Nullable error))completion;

#pragma mark Toggle Watch Face

/// Switches to a watch face and modifies all its module styles
/// - Parameters:
///   - slotIndex: The target slot index (0-10) to switch to
///   - styleArray: Array of module styles to apply. Pass nil to only switch watch face without modifying styles
///   - completion: The completion handler called when the operation completes
+ (void)toggleWatchfaceWithSlotIndex:(NSInteger)slotIndex
                   modulesStyleArray:(NSArray<NSNumber *> *_Nullable)styleArray
                          completion:(FitCloudCompletionHandler)completion;

#pragma mark Delete the watchface

/// Delete the watchface
/// - Parameters:
///   - watchfaceNo: the watchface No.
///   - completion: the completion callback
+ (void)deleteWatchface:(NSInteger)watchfaceNo completion:(FitCloudCompletionHandler)completion;

/// Delete the watchface with slot index
/// - Parameters:
///   - slotIndex: the slot index, 0～10
///   - completion: the completion callback
+ (void)deleteWatchfaceWithSlotIndex:(NSInteger)slotIndex completion:(FitCloudCompletionHandler)completion;

#pragma mark Women's Health Settings

/// Configures women's health settings
/// - Parameters:
///   - whSetting: The women's health settings information
///   - block: The completion handler called when the operation completes
+ (void)setWomenHealthConfig:(FitCloudWomenHealthSetting *_Nonnull)whSetting
                       block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Get Women's Health Settings

/// Retrieves women's health settings
/// - Parameters:
///   - block: The completion handler called with the women's health settings
+ (void)getWomenHealthSettingWithBlock:(FitCloudWomenHealthSettingResultBlock _Nullable)block;

#pragma mark Classroom Mode

/// Configures classroom mode settings
/// - Parameters:
///   - classroomModeSetting: The classroom mode settings
///   - completion: The completion handler called when the operation completes
+ (void)setClassroomMode:(FitCloudClassroomModeSettingsModel *_Nonnull)classroomModeSetting
              completion:(FitCloudCompletionHandler _Nullable)completion;

/// Retrieves classroom mode settings
/// - Parameters:
///   - completion: The completion handler called with the classroom mode settings
+ (void)queryClassroomModeSettingWithCompletion:
    (void (^_Nullable)(BOOL success,
                       FitCloudClassroomModeSettingsModel *_Nullable classroomModeSetting,
                       NSError *_Nullable error))completion;

#pragma mark Emotion Settings

/// Configures emotion monitoring settings
/// - Parameters:
///   - settings: The emotion monitoring settings
///   - completion: The completion handler called when the operation completes
+ (void)sendEmotionSettings:(FitCloudEmotionSettingsModel *_Nonnull)settings
                 completion:(FitCloudCompletionHandler _Nullable)completion;

/// Retrieves emotion monitoring settings
/// - Parameters:
///   - completion: The completion handler called with the emotion monitoring settings
///     - success: Whether the operation was successful
///     - settings: The retrieved emotion monitoring settings
///     - error: Error information if operation fails, nil on success
+ (void)queryEmotionSettingsWithCompletion:(void (^_Nullable)(BOOL success,
                                                              FitCloudEmotionSettingsModel *_Nullable settings,
                                                              NSError *_Nullable error))completion;

#pragma mark Lovers Features

/// Send lovers bonding notification to the device
/// - Parameters:
///   - notification: lovers bonding notification
///   - completion: the completion callback
+ (void)sendLoversBondingNotifcation:(FITCLOUDLOVERSBONDINGNOTIFICATION)notification
                          completion:(FitCloudCompletionHandler _Nullable)completion;

/// Callback the lovers message send result
/// - Parameters:
///   - result: the lovers message send result
///   - completion: the completion callback
+ (void)callbackLoversMessageSendResult:(FITCLOUDLOVERSMESSAGESENDRESULT)result
                             completion:(FitCloudCompletionHandler _Nullable)completion;

/// Set the love memorial day
/// - Parameters:
///   - loveMemorialDay: the love memorial day
///   - completion: the completion callback
+ (void)setLoveMemorialDay:(NSDate *)loveMemorialDay completion:(FitCloudCompletionHandler _Nullable)completion;

/// Set love memorial day reminder settings
/// - Parameters:
///   - hour: The hour component of reminder time (0-23), default 10
///   - minute: The minute component of reminder time (0-59), default 0
///   - daysInAdvance: Number of days in advance to remind, default 0
///   - completion: A completion handler called when setting completes. Parameters:
///     - success: Whether setting was successful
///     - error: Error information if setting fails, nil on success
+ (void)sendLoveMemorialDayReminderHour:(NSNumber *_Nullable)hour
                                 minute:(NSNumber *_Nullable)minute
                          daysInAdvance:(NSNumber *_Nullable)daysInAdvance
                             completion:(FitCloudCompletionHandler _Nullable)completion;

/// Received the lover message
/// - Parameters:
///   - message: the lover message
///   - completion: the completion callback
+ (void)receivedLoverMessage:(NSString *)message completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Other Modules Firmware Version

/// Query other modules firmware version
/// - Parameters:
///   - completion: The completion handler called with the firmware version
+ (void)queryOtherModulesFirmwareVersionsWithCompletion:
    (FitCloudOtherModulesFirmwareVersionQueryCompletion _Nullable)completion;

#pragma mark Lock Screen Settings

/// Configure lock screen settings
/// - Parameters:
///   - lockScreenSetting: The lock screen settings to apply
///   - block: The completion handler called when the operation completes
+ (void)setLockScreenSetting:(FitCloudLockScreenSetting *_Nonnull)lockScreenSetting
                       block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Exit Sleep Mode

/// Actively exit sleep mode from the app
/// - Parameters:
///   - block: The completion handler called when the operation completes
+ (void)exitSleepWithBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Synchronize the user language to the watch device

/// Synchronize the user language to the watch device
/// - Parameters:
///   - completion: A completion handler called with the result. Parameters:
///     - success: Whether the sync was successful
///     - error: Error information if sync fails, nil on success
/// - Warning: This method is only available if `watchPreferLang` of the FitCloudOption is not set to a specific language (e.g. `FITCLOUDLANGUAGE_ENGLISH`) during FitCloudKit initialization.
///
/// Priority order:
///    1. `watchPreferLang` of the FitCloudOption
///    2. iOS system language, if `preferSyncSystemLang` of the FitCloudOption is YES, may not effective for Apple's Per-App Language Settings.
///    3. App language
+ (void)syncUserLanguageToWatchWithCompletion:(void (^_Nullable)(BOOL success, NSError *_Nullable error))completion;

#pragma mark Synchronize a specific language to the watch device

/// Synchronize a specific language to the watch device
/// - Parameters:
///   - lang: The language to set
///   - completion: A completion handler called with the result. Parameters:
///     - success: Whether the sync was successful
///     - error: Error information if sync fails, nil on success
/// - Warning: This method will change the `watchPreferLang` of the FitCloudOption to the specified language if the language is different from the current, and then synchronize the language to the watch device.
+ (void)syncSpecificLanguageToWatch:(FITCLOUDLANGUAGE)lang
                         completion:(void (^_Nullable)(BOOL success, NSError *_Nullable error))completion;

#pragma mark - Query the current language of the watch device

/// Query the current language of the watch device
/// - Parameters:
///   - completion: A completion handler called with the result. Parameters:
///     - success: Whether the query was successful
///     - lang: The current language of the watch device
///     - error: Error information if query fails, nil on success
+ (void)queryWatchLanguageWithCompletion:
    (void (^_Nullable)(BOOL success, FITCLOUDLANGUAGE lang, NSError *_Nullable error))completion;

#pragma mark - Query the supported languages of the watch device
/// Query the supported languages of the watch device
/// - Parameters:
///   - completion: A completion handler called with the result. Parameters:
///     - success: Whether the query was successful
///     - supportedLanguages: Array of supported languages on the watch device, array elements are of type FITCLOUDLANGUAGE
///     - error: Error information if query fails, nil on success
+ (void)queryWatchSupportedLanguagesWithCompletion:(void (^_Nullable)(BOOL success,
                                                                      NSArray<NSNumber *> *_Nullable supportedLanguages,
                                                                      NSError *_Nullable error))completion;

#pragma mark - Watch language utilities

/// Get the Chinese display name for a language
/// - Parameters:
///   - language: The watch language
/// - Returns: The Chinese display name of the language
+ (NSString *)cnDisplayNameOfWatchLanguage:(FITCLOUDLANGUAGE)language;

#pragma mark - Query the device serial number

/// Query Device Serial Number
/// - Parameters:
///   - completion: the completion callback
///     - success: Whether the query was successful
///     - sn: the serial number of the device if query is successful, otherwise nil
///     - error: Error information if query fails, nil on success
+ (void)queryDeviceSerialNumberWithCompletion:
    (void (^_Nullable)(BOOL success, NSString *_Nullable sn, NSError *_Nullable error))completion;

#pragma mark Supported Games

/// Get the list of games supported by the watch
/// - Parameters:
///   - block: The completion handler called with the supported games
+ (void)getSupportedGamesWithBlock:(FitCloudSupportedGamesResultBlock _Nullable)block;

#pragma mark Top 3 Game Records

/// Get the top 3 records across all games
/// - Parameters:
///   - block: The completion handler called with the top 3 records
+ (void)getTop3RankGameRecordsWithBlock:(FitCloudTop3RankGameRecordsResultBlock _Nullable)block;

#pragma mark Single Game Top 3 Records

/// Get the top 3 records for a specific game
/// - Parameters:
///   - gameNo: The game number to query
///   - block: The completion handler called with the top 3 records
+ (void)getSingleGameTop3RankGameRecords:(NSInteger)gameNo
                               withBlock:(FitCloudTop3RankGameRecordsResultBlock _Nullable)block;

#pragma mark Game Skins

/// Get skin information for all games on the watch
/// - Parameters:
///   - block: The completion handler called with the game skin information
+ (void)getAllGameSkinsWithBlock:(FitCloudAllGameSkinsResultBlock _Nullable)block;

#pragma mark Game Ranking Trends

/// Set game ranking trends
/// - Parameters:
///   - trendsArray: Array of ranking trends, maximum 60 entries
///   - block: The completion handler called when the operation completes
+ (void)setGameRankingTrendsArray:(NSArray<FitCloudGameRankingTrend *> *)trendsArray
                       completion:(FitCloudCompletionHandler _Nullable)block;

#pragma mark - Game Play Statistics

/// Query game play count statistics from the watch
/// - Parameters:
///   - completion: A completion handler called when the query completes. Parameters:
///     - succeed: Whether the query was successful
///     - statistics: The game play statistics if query successful, nil otherwise
///     - error: Error information if query fails, nil on success
+ (void)queryGamePlayCountStatisticsWithCompletion:
    (void (^_Nullable)(BOOL succeed,
                       FitCloudGamePlayCountStatisticsModel *_Nullable statistics,
                       NSError *_Nullable error))completion;

#pragma mark Screen and Vibration Settings

/// Get screen duration, brightness, vibration and other settings
/// - Parameters:
///   - block: The completion handler called with the settings information
+ (void)getScreenAndVibrateSettingsWithBlock:(FitCloudScreenAndVibrateSettingsResultBlock _Nullable)block;

#pragma mark Screen Resolution

/// Get screen resolution information
/// - Parameters:
///   - block: The completion handler called with the resolution information
+ (void)getScreenResolutionWithBlock:(FitCloudScreenResolutionResultBlock _Nullable)block;

#pragma mark Photo Push Parameters

/// Get photo album push feature parameters
/// - Parameters:
///   - block: The completion handler called with the parameters
+ (void)getPhotoPushParamsWithBlock:(FitCloudPhotoAlbumParamsResultBlock _Nullable)block;

#pragma mark Query the supported workout types on the watch

/// Query the supported workout types on the watch
/// - Parameters:
///   - completion: A completion handler called with the result.
///     - success: Whether the query was successful
///     - workoutTypesArray: The array of supported workout types, nil if query fails
///     - error: Error information if query fails, nil on success
+ (void)querySupportedWorkoutOnWatchWithCompletion:(void (^_Nullable)(BOOL success,
                                                                      NSArray<NSNumber *> *_Nullable workoutTypesArray,
                                                                      NSError *_Nullable error))completion;

#pragma mark - Query the workout slots on the watch

/// Query the workout slots on the watch
/// - Parameters:
///   - completion: A completion handler called with the result.
///     - success: Whether the query was successful
///     - workoutSlots: The array of workout slots, nil if query fails
///     - error: Error information if query fails, nil on success
+ (void)queryWorkoutSlotsOnWatchWithCompletion:
    (void (^_Nullable)(BOOL success, NSArray<FitCloudWorkoutSlot *> *_Nullable workoutSlots, NSError *_Nullable error))
        completion;

#pragma mark - Edit workout slots on Watch

/// Query editable workout slots on the watch
/// - Parameters:
///   - completion: A completion handler called with the result.
///     - success: Whether the query was successful
///     - workoutSlots: The array of editable workout slots, nil if query fails
///     - error: Error information if query fails, nil on success
+ (void)queryEditableWorkoutSlotsOnWatchWithCompletion:
    (void (^_Nullable)(BOOL success,
                       NSArray<FitCloudEditableWorkoutSlotModel *> *_Nullable workoutSlots,
                       NSError *_Nullable error))completion;

/// Update editable the workout slots on the watch
/// - Parameters:
///   - workoutSlots: Array of workout slots; if the workout type of a slot is set to nil, it means to remove the workout item in that slot
///   - completion: The completion handler called when the operation completes
+ (void)updateEditableWorkoutSlotsOnWatch:(NSArray<FitCloudEditableWorkoutSlotModel *> *)workoutSlots
                               completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark QR Code Features

/// Get the list of supported payment and business card QR code features
/// - Parameters:
///   - block: The completion handler called with the supported features
+ (void)getWatchSpecifiedSupportedMoneyReceiveAndBusinessQRCodeFeaturesWithBlock:
    (FitCloudQRCodeFeaturesResultBlock _Nullable)block;

#pragma mark Medal Management

/// Set medal list (sync medals from phone to watch)
/// - Parameters:
///   - medals: The array of medals to sync
///   - block: The completion handler called when the operation completes
+ (void)setMedals:(NSArray<FitCloudMedal *> *_Nullable)medals block:(FitCloudCompletionHandler _Nullable)block;

/// Get medal list from the watch
/// - Parameters:
///   - block: The completion handler called with the medal list
+ (void)getMedalsWithBlock:(FitCloudMedalsResultBlock _Nullable)block;

#pragma mark Schedule Types

/// Get supported schedule types from the watch
/// - Parameters:
///   - block: The completion handler called with the supported schedule types
+ (void)getSupportedSchedulesWithBlock:(FitCloudSupportedSchedulesResultBlock _Nullable)block;

#pragma mark Screen and Vibration Configuration

/// Configure screen duration, brightness, vibration and other settings
/// - Parameters:
///   - screenSettings: The screen settings to apply
///   - vibrateSettings: The vibration settings to apply
///   - block: The completion handler called when the operation completes
+ (void)setScreenSettings:(FitCloudScreenSetting *)screenSettings
          vibrateSettings:(FitCloudVibrateSetting *)vibrateSettings
               completion:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Find Watch

/// Find watch (triggers vibration or sound alert on success)
/// - Parameters:
///   - comletion: The completion handler called when the operation completes
+ (void)findWatchWithCompletion:(FitCloudCompletionHandler _Nullable)comletion;

/// Stop finding watch
/// - Parameters:
///   - comletion: The completion handler called when the operation completes
+ (void)stopFindWatchWithCompletion:(FitCloudCompletionHandler _Nullable)comletion;

#pragma mark Factory Reset

/// Restore watch to factory settings
/// - Parameters:
///   - block: The completion handler called when the operation completes
+ (void)restoreAsFactorySettingsWithBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Power Management

/// Turn off the watch
/// - Parameters:
///   - block: The completion handler called when the operation completes
+ (void)turnOffWithBlock:(FitCloudCompletionHandler _Nullable)block;

/// Reboot the watch
/// - Parameters:
///   - block: The completion handler called when the operation completes
+ (void)rebootWithBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Custom Broadcast Key

/// Set custom broadcast data field key1
/// - Parameters:
///   - keyData: Custom key data, must be 6 bytes and byte order must be managed by caller
///   - block: The completion handler called when the operation completes
+ (void)setCustomBroadcastKey:(NSData *)keyData withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Location Services

/// Notify watch of current app location service status
/// - Parameters:
///   - state: The app location service state
///   - block: The completion handler called when the operation completes
+ (void)notifyAppLocServiceState:(APPLOCATIONSERVICESTATE)state withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark QR Code Push

/// Push payment or business card QR code
/// - Parameters:
///   - qrcode: The QR code type
///   - content: The QR code content
///   - block: The completion handler called when the operation completes
+ (void)sendQRCode:(FITCLOUDQRCODE)qrcode
           content:(NSString *)content
         withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Watch Launch Vibration

/// Set watch launch vibration parameters
/// - Parameters:
///   - param: The vibration parameters
///   - block: The completion handler called when the operation completes
+ (void)setWatchLaunchVibrateParam:(FitCloudWatchLaunchVibrateSetting *)param
                         withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Message Management

/// Delete stored messages from watch
/// - Parameters:
///   - deleteIndex: Index to delete (0 to n-1, 0 is newest), valid when shouldDeleteAll is false
///   - shouldDeleteAll: Whether to delete all messages
///   - block: The completion handler called when the operation completes
+ (void)deleteWatchMessageWithIndex:(NSInteger)deleteIndex
                    shouldDeleteAll:(BOOL)shouldDeleteAll
                          withBlock:(FitCloudCompletionHandler _Nullable)block;

/// Dismiss current message display on watch
/// - Parameters:
///   - block: The completion handler called when the operation completes
+ (void)dismissCurrentWatchMessageWithBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Game Lock

/// Configure game lock settings
/// - Parameters:
///   - setting: The game lock settings to apply
///   - block: The completion handler called when the operation completes
+ (void)setGamePasscodeSetting:(FitCloudGamePasscodeSetting *_Nonnull)setting
                         block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Find Phone

/// Notify watch that find phone ring playback has ended
/// - Parameters:
///   - block: The completion handler called when the operation completes
+ (void)notifyAppFindiPhoneRingPlayEndWithBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Third-party Integration

/// Send Alipay IoT data
/// - Parameters:
///   - aliotData: The Alipay IoT data
///   - block: The completion handler called when the operation completes
+ (void)sendAliotData:(NSData *)aliotData withBlock:(FitCloudCompletionHandler _Nullable)block;

/// Send NetEase Cloud Music bridge data
/// - Parameters:
///   - data: The NetEase Cloud Music bridge data
+ (void)sendNetEaseBridgeData:(NSData *)data;

/// Send WeChat Pay authentication bridge data
/// - Parameters:
///   - data: The WeChat Pay authentication bridge data
+ (void)sendWPAuthBridgeData:(NSData *)data;

/// Send StarBurst AI bridge data
/// - Parameters:
///   - data: The StarBurst AI bridge data
+ (void)sendStarBurstAIBridgeData:(NSData *)data;

/// Send Skyworth PV data
/// - Parameters:
///   - stations: PV power station data, maximum 6 stations (extras ignored)
///   - block: The completion handler called when the operation completes
+ (void)sendSkyworthPVData:(NSArray<SkyworthPVPowerStationObject *> *)stations
                 withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark Cricket Match Data

/// Send upcoming cricket match data
/// - Parameters:
///   - matches: Match data, maximum 2 matches
///   - block: The completion handler called when the operation completes
+ (void)sendUpcomingCricketMatchData:(NSArray<FitCloudCricketUpcomingMatch *> *)matches
                           withBlock:(FitCloudCompletionHandler _Nullable)block;

/// Send live cricket match data
/// - Parameters:
///   - matches: Match data, maximum 2 matches
///   - block: The completion handler called when the operation completes
+ (void)sendLiveCricketMatchData:(NSArray<FitCloudCricketLiveMatch *> *)matches
                       withBlock:(FitCloudCompletionHandler _Nullable)block;

/// Send ended cricket match data
/// - Parameters:
///   - matches: Match data, maximum 2 matches
///   - block: The completion handler called when the operation completes
+ (void)sendEndedCricketMatchData:(NSArray<FitCloudCricketEndedMatch *> *)matches
                        withBlock:(FitCloudCompletionHandler _Nullable)block;

/// Set cricket match score list order
/// - Parameters:
///   - match1order: Match 1 order
///   - match2order: Match 2 order
///   - block: The completion handler called when the operation completes
+ (void)sendCricketMatchScoreListOrderWith:(FitCloudCricketMatchScoreOrder *)match1order
                               match2order:(FitCloudCricketMatchScoreOrder *)match2order
                                 withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark GPS Related Features

/// Report GPS location data to the watch
/// - Parameters:
///   - locationDataModel: The GPS location data model
///   - completion: A completion block called when the operation finishes. Parameters:
///     - succeed: Whether the operation was successful
///     - error: Error information if operation fails, nil on success
+ (void)reportGPSLocationData:(FitCloudLocationDataModel *)locationDataModel
               withCompletion:(void (^_Nullable)(BOOL succeed, NSError *error))completion;

#pragma mark GPS File Related Features

/// GPS File refers to GPS EPO (Extended Prediction Orbit) file, which contains
/// satellite orbital data to enable faster GPS positioning and acquisition.

/// Check if the GPS file at the specified path has expired
/// - Parameters:
///   - filePath: The path to the GPS file to check
///   - error: On failure, contains error information about why the check failed
/// - Returns: `true` if the GPS file has expired, `false` if it has not expired
///
/// - Experiment: This method helps you to check the expiration status of a GPS EPO (Extended Prediction Orbit) file stored locally on the iPhone device.
+ (BOOL)isGPSFileExpired:(NSString *)filePath error:(NSError **)error;

/// Query whether the watch device currently allows GPS file upload
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - allowUpload: Whether GPS file upload is currently allowed
///     - error: Error information if query fails
+ (void)queryWhetherWatchDeviceAllowsUploadGPSFileNowWithCompletion:
    (void (^_Nullable)(BOOL success, BOOL allowUpload, NSError *_Nullable error))completion;

/// Queries the expiration time of the GPS file on the watch device
/// - Parameters:
///   - completion: A completion handler called when the query finishes
///   - success: Whether the query was successful
///   - expireTimeModel: The expiration time model containing GPS week number and time of week, nil if query failed
///   - error: An error object that indicates why the query failed, or nil if successful
+ (void)queryGPSFileOnWatchDeviceExpireTimeWithCompletion:
    (void (^_Nullable)(BOOL success,
                       FitCloudGPSFileExpireTimeModel *_Nullable expireTimeModel,
                       NSError *_Nullable error))completion;

/// Query current GPS file state on watch device
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - state: The GPS file state (unknown/not exist/good/need update/expired)
///     - error: Error information if query fails
+ (void)queryGPSFileStateOnWatchDeviceWithCompletion:
    (void (^_Nullable)(BOOL success, FITCLOUDWATCHGPSFILESTATE state, NSError *_Nullable error))completion;

/// Enter GPS file upload mode on the watch device
/// - Parameters:
///   - completion: A completion handler called with the result. Parameters:
///     - success: Whether entering upload mode was successful
///     - error: Error information if operation fails, nil on success
+ (void)enterGPSFileUploadModeWithCompletion:(void (^_Nullable)(BOOL success, NSError *_Nullable error))completion;

/// Delete the GPS file on the watch device
/// - Parameters:
///   - completion: A completion handler called with the result. Parameters:
///     - success: Whether the operation was successful
///     - error: Error information if operation fails, nil on success
+ (void)deleteGPSFileOnWatchDeviceWithCompletion:(void (^_Nullable)(BOOL success, NSError *_Nullable error))completion;

#pragma mark Navigation

/// The navigation start callback
/// - Parameters:
///   - map: the navigation map
///   - naviType: navi type
///   - completion: completion callback
+ (void)onNaviStartWithMap:(FITCLOUDROUTEPLANMAPPROVIDER)map
                      type:(FITCLOUDROUTEPLANNAVITYPE)naviType
            withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// The navigation guide kind callback
/// - Parameters:
///   - guideKind: the guide kind
///   - completion: completion callback
+ (void)onNaviGuideKind:(FITCLOUDROUTEPLANGUIDEKIND)guideKind
         withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// The navigation guide text callback
/// - Parameters:
///   - guideText: the guide text
///   - completion: completion callback
+ (void)onNaviGuideText:(NSString *)guideText withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// The remain time for navigation update callback
/// - Parameters:
///   - remainTime: the remain time in seconds
///   - completion: completion callback
+ (void)onNaviRemainTimeUpdate:(NSInteger)remainTime withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// The remain distance for navigation update callback
/// - Parameters:
///   - remainDistance: the remain distance in meters
///   - completion: completion callback
+ (void)onNaviRemainDistanceUpdate:(NSInteger)remainDistance
                    withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// The navigation arrive destination callback
/// - Parameters:
///   - completion: completion callback
+ (void)onNaviArriveDestination:(NSString *_Nullable)destination
                 withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// The naviagation exit callback
/// - Parameters:
///   - completion: completion callback
+ (void)onNaviExitWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark 电子卡包

/// Query the electronic cards from the smart watch
/// - Parameters:
///   - block: the electronic cards query result
+ (void)getECardsWithBlock:(FitCloudECardsResultBlock _Nullable)block;

/// Set the electronic card
/// - Parameters:
///   - ecard: the electronic card
///   - block: the electronic card set response
+ (void)setECard:(FitCloudECard *)ecard withBlock:(FitCloudCompletionHandler _Nullable)block;

/// sort the electronic cards
/// - Parameters:
///   - idArray: the electronic card id array
///   - block: the electronic cards sort response
+ (void)sortECardsWithIdArray:(NSArray<NSNumber *> *)idArray withBlock:(FitCloudCompletionHandler _Nullable)block;

/// delete the electronic cards
/// - Parameters:
///   - idArray: the electronic card id array
///   - block: the electronic cards delete response
+ (void)deleteECardsWithIdArray:(NSArray<NSNumber *> *)idArray withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark - Today's Fortune Data

/// Send today's fortune data to the smart watch
/// - Parameters:
///   - fortuneData: the today's fortune data
///   - completion: the today's fortune data send response
+ (void)sendTodayFortuneData:(FitCloudTodayFortuneDataModel *)fortuneData
              withCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark - Talisman

/// Send talisman data to the smart watch
/// - Parameters:
///   - talismanData: the talisman data
///   - completion: the talisman data send response
+ (void)sendTalismanData:(FitCloudTalismanDataModel *)talismanData
          withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Query current talisman selected from watch side and about to display on the app side
/// - Parameters:
///   - completion: the query response
///     - success: Whether the operation was successful
///     - talisman: the selected talisman type
///     - error: Error information if operation fails, nil on success
+ (void)querySelectedTalismanWithCompletion:
    (void (^_Nullable)(BOOL success, FitCloudTalismanType talisman, NSError *_Nullable error))completion;

#pragma mark - Yoga Audio

/// Query yoga audio info from the smart watch
/// - Parameters:
///   - completion: the yoga audio info query response
///     - success: Whether the operation was successful
///     - currentYogaAudioType: the current yoga audio type
///     - lastUploadDate: the last yoga audio upload date
///     - error: Error information if operation fails, nil on success
+ (void)queryYogaAudioInfoWithCompletion:(void (^_Nullable)(BOOL success,
                                                            FitCloudYogaAudioType currentYogaAudioType,
                                                            NSDate *_Nullable lastUploadDate,
                                                            NSError *_Nullable error))completion;

/// Send yoga audio file to the smart watch
/// This method should be called on a background thread if possible
/// - Parameters:
///   - audioFilePath: Path to the yoga audio file (binary OTA format, not a standard audio file)
///   - progressHandler: yoga audio upload progress callback
///     - progress: progress value, range 0.0–1.0
///   - completionHandler: The completion handler called when the transfer completes
///     - success: whether upgrade success
///     - avgSpeed: the avg transfer speed, kB/s
///     - error: error information if failed
+ (void)sendYogaAudio:(NSString *_Nonnull)audioFilePath
             progress:(void (^_Nullable)(CGFloat progress))progressHandler
           completion:(void (^_Nullable)(BOOL success, CGFloat avgSpeed, NSError *_Nullable error))completionHandler;

/// Cancel the ongoing yoga audio file transfer if needed
/// - Parameters:
///   - completion: The completion handler called when the cancellation completes
///     - success: whether the cancellation succeeded
///     - error: error information if failed
+ (void)cancelSendYogaAudioIfNeededWithCompletion:(void (^_Nullable)(BOOL success, NSError *_Nullable error))completion;

#pragma mark - 其他

/// 设置运动极限心率 (Set maximum exercise heart rate)
/// - Parameters:
///   - value: 运动极限心率 (maximum exercise heart rate)
///   - completion: the completion callback
+ (void)setMaxExerciseHeartRate:(NSInteger)value withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// 获取运动极限心率 (Query maximum exercise heart rate)
/// - Parameters:
///   - completion: the completion callback
+ (void)queryMaxExerciseHeartRateWithCompletion:
    (void (^_Nullable)(BOOL success, NSInteger maxExerciseHeartRate, NSError *_Nullable error))completion;

/// 查询手表上的静息心率数据
/// - Parameters:
///   - completion: 结果回调
+ (void)queryRestingHRWithCompletion:(FitCloudRestingHRQueryCompletion _Nullable)completion;

#pragma mark - 耳机仓 (EarbudCase)

/// 设置耳机仓歌词颜色 (Set earbud case lyrics color)
/// - Parameters:
///   - lyricsColor: 歌词颜色 (lyrics color)
///   - completion: the completion callback
+ (void)setEarbudCaseLyricsColor:(UIColor *)lyricsColor withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// 查询耳机仓歌词颜色 (Query earbud case lyrics color)
/// - Parameters:
///   - completion: the completion callback
+ (void)queryEarbudCaseLyricsColorWithCompletion:
    (void (^_Nullable)(BOOL success, UIColor *_Nullable lyricsColor, NSError *_Nullable error))completion;

/// 设置耳机仓充电壁纸是否常亮 (Set earbud case charging wallpaper whether always bright)
/// - Parameters:
///   - alwaysBright: 是否常亮
///   - completion: the completion callback
+ (void)setEarbudCaseChargingWallpaperAlwaysBright:(BOOL)alwaysBright
                                    withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// 查询耳机仓充电壁纸是否常亮 (Query earbud case charging wallpaper whether always bright)
/// - Parameters:
///   - completion: the completion callback
+ (void)queryEarbudCaseChargingWallpaperWhetherAlwaysBrightWithCompletion:
    (void (^_Nullable)(BOOL success, BOOL alwaysBright, NSError *_Nullable error))completion;

/// 设置耳机仓鼠标起始点预设 (Set earbud case mouse start point preset)
/// - Parameters:
///   - preset: 预设，取值范围从 0 开始
///   - completion: the completion callback
+ (void)setEarbudCaseMouseStartPointPreset:(NSInteger)preset
                            withCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// 查询耳机仓鼠标起始点预设 (Query earbud case mouse start point preset)
/// - Parameters:
///   - completion: the completion callback
///     - success: 是否查询成功
///     - currentPreset: 当前预设，取值范围从 0 开始
///     - totalPresetsCount: 预设总数
+ (void)queryEarbudCaseMouseStartPointPresetWithCompletion:(void (^_Nullable)(BOOL success,
                                                                              NSInteger currentPreset,
                                                                              NSInteger totalPresetsCount,
                                                                              NSError *_Nullable error))completion;

#pragma mark - 耳机 (Earbuds)

/// Query the current equalizer preset of the earbuds
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - currentEQ: The current equalizer preset
///     - error: Error information if query fails, nil on success
+ (void)queryEarbudsEqualizerWithCompletion:
    (void (^_Nullable)(BOOL success, FitCloudPresetEQ currentEQ, NSError *_Nullable error))completion;

/// Set the equalizer preset for the earbuds
/// - Parameters:
///   - eq: The equalizer preset to apply
///   - completion: A completion handler called when the operation completes
+ (void)setEarbudsEqualizer:(FitCloudPresetEQ)eq completion:(FitCloudCompletionHandler _Nullable)completion;

/// Query the current noise reduction mode of the earbuds
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - mode: The current noise reduction mode
///     - error: Error information if query fails, nil on success
+ (void)queryEarbudsNoiseReductionModeWithCompletion:
    (void (^_Nullable)(BOOL success, FitCloudNoiseReductionMode mode, NSError *_Nullable error))completion;

/// Set the noise reduction mode for the earbuds
/// - Parameters:
///   - mode: The noise reduction mode to apply
///   - completion: A completion handler called when the operation completes
+ (void)setEarbudsNoiseReductionMode:(FitCloudNoiseReductionMode)mode
                          completion:(FitCloudCompletionHandler _Nullable)completion;

/// Query the current low latency mode of the earbuds
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - mode: The current low latency mode
///     - error: Error information if query fails, nil on success
+ (void)queryEarbudsLowLatencyModeWithCompletion:
    (void (^_Nullable)(BOOL success, FitCloudLowLatencyMode mode, NSError *_Nullable error))completion;

/// Set the low latency mode for the earbuds
/// - Parameters:
///   - mode: The low latency mode to apply
///   - completion: A completion handler called when the operation completes
+ (void)setEarbudsLowLatencyMode:(FitCloudLowLatencyMode)mode
                      completion:(FitCloudCompletionHandler _Nullable)completion;

/// Query the current status information of the earbuds
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - statusInfo: The earbuds status information
///     - error: Error information if query fails, nil on success
+ (void)queryEarbudsStatusWithCompletion:(void (^_Nullable)(BOOL success,
                                                            FitCloudEarbudsStatusInfoModel *_Nullable statusInfo,
                                                            NSError *_Nullable error))completion;

/// Query the firmware version of the earbuds
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - version: The firmware version string
///     - error: Error information if query fails, nil on success
+ (void)queryEarbudsFirmwareVersionWithCompletion:
    (void (^_Nullable)(BOOL success, NSString *_Nullable version, NSError *_Nullable error))completion;

/// Query the find status information of the earbuds
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - statusInfo: The earbuds find status information
///     - error: Error information if query fails, nil on success
+ (void)queryEarbudsFindStatusInfoWithCompletion:
    (void (^_Nullable)(BOOL success,
                       FitCloudEarbudsFindStatusInfoModel *_Nullable statusInfo,
                       NSError *_Nullable error))completion;

/// Trigger the find earbud function for the specified side
/// - Parameters:
///   - side: The side of the earbud to find
///   - completion: A completion handler called when the operation completes
+ (void)findEarbudWithSide:(FitCloudEarbudSide)side completion:(FitCloudCompletionHandler _Nullable)completion;

/// Stop the find earbud function for the specified side
/// - Parameters:
///   - side: The side of the earbud to stop finding
///   - completion: A completion handler called when the operation completes
+ (void)stopFindEarbudWithSide:(FitCloudEarbudSide)side completion:(FitCloudCompletionHandler _Nullable)completion;

/// Query the current bluetooth name and mac address of the earbuds
/// - Parameters:
///   - completion: A completion handler called with the query result. Parameters:
///     - success: Whether the query was successful
///     - bluetoothName: The bluetooth name of the earbuds
///     - macAddress: The mac address of the earbuds
///     - error: Error information if query fails, nil on success
+ (void)queryEarbudsBluetoothNameAndMacAddressWithCompletion:(void (^_Nullable)(BOOL success,
                                                                                NSString *_Nullable bluetoothName,
                                                                                NSString *_Nullable macAddress,
                                                                                NSError *_Nullable error))completion;

#pragma mark - 激光测量

/// 开始激光测量
/// - Parameters:
///   - durationInSeconds: 测量时长，单位：秒，时长范围 1～255
///   - completion: the completion callback
///
/// >Important: the valid measurement duration is from 1s to 255s
+ (void)startLaserMeasurementWithDuration:(NSInteger)durationInSeconds
                               completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

/// 结束激光测量
/// - Parameters:
///   - completion: the completion callback
+ (void)stopLaserMeasurementWithCompletion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

/// 查询激光测量状态
/// - Parameters:
///   - completion: the completion callback
+ (void)queryLaserMeasurementStatusWithCompletion:(void (^_Nullable)(BOOL succeed,
                                                                     FITCLOUDWEARINGSTATUS wearingStatus,
                                                                     FITCLOUDLASERMEASUREMENTSTATUS measurementStatus,
                                                                     NSError *_Nullable error))completion;

#pragma mark - Muslim prayer

/// Set the muslim prayer alarm clock
/// - Parameters:
///   - alarmClock: the alarm clock
///   - completion: the completion callback
+ (void)setMuslimPrayerAlarmClock:(FitCloudMuslimPrayerAlarmClockModel *)alarmClock
                       completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

/// Set the current islamic events information
/// - Parameters:
///   - events: the islamic events, with maximum 6 events
///   - completion: the completion callback
+ (void)setCurrentIslamicEvents:(NSArray<FitCloudIslamicEventModel *> *)events
                     completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

/// Set the kaaba data information
/// - Parameters:
///   - events: the kaaba data
///   - completion: the completion callback
+ (void)setKaabaData:(FitCloudKaabaModel *)kaabaData
          completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

#pragma mark - App Side Permission Status

/// Send app-side permission status array to watch
/// - Parameters:
///   - permissionStatusArray: Array of permission status models containing app-side permission information
///   - completion: A completion handler called when sending completes. Parameters:
///     - succeed: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendAppSidePermissionStatusArray:(NSArray<FitCloudAppSidePermissionStatusModel *> *)permissionStatusArray
                              completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

#pragma mark - Go More Algorithm

/// Send GoMore algorithm key query result to watch
/// - Parameters:
///   - code: The return code indicating query result status
///   - key: The algorithm key string if query successful, nil otherwise
///   - completion: A completion handler called when sending completes. Parameters:
///     - succeed: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendGoMoreAlgorithmKeyQueryResultWithCode:(FITCLOUDGOMOREALGORITHMKEYRETURNCODE)code
                                              key:(NSString *_Nullable)key
                                       completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

#pragma mark - Parent Control

/// Send parent control settings to the watch
/// - Parameters:
///   - settings: The parent control settings model containing configuration options
///   - completion: A completion handler called when sending completes. Parameters:
///     - succeed: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendParentControlSettings:(FitCloudParentControlSettingsModel *)settings
                       completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

/// Query parent control settings from the watch
/// - Parameters:
///   - completion: A completion handler called when the query completes. Parameters:
///     - succeed: Whether the query was successful
///     - settings: The parent control settings if query successful, nil otherwise
///     - error: Error information if query fails, nil on success
+ (void)queryParentControlSettingsWithCompletion:
    (void (^_Nullable)(BOOL succeed, FitCloudParentControlSettingsModel *_Nullable settings, NSError *_Nullable error))
        completion;

#pragma mark - App Usage Statistics

/// Query app usage count statistics from the watch
/// - Parameters:
///   - completion: A completion handler called when the query completes. Parameters:
///     - succeed: Whether the query was successful
///     - statistics: The app usage statistics if query successful, nil otherwise
///     - error: Error information if query fails, nil on success
+ (void)queryAppUsageCountStatisticsWithCompletion:
    (void (^_Nullable)(BOOL succeed,
                       FitCloudAppUsageCountStatisticsModel *_Nullable statistics,
                       NSError *_Nullable error))completion;

/// Reset app usage statistics on the watch, including app usage counts and durations
/// - Parameters:
///   - completion: A completion handler called when the reset completes. Parameters:
///     - succeed: Whether the reset was successful
///     - error: Error information if reset fails, nil on success
+ (void)resetAppUsageStatisticsWithCompletion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

#pragma mark - AI Health

/// Sends an AI-generated health analysis report to the watch
/// - Parameters:
///   - report: The AI health analysis report model containing the analysis results
///   - completion: A completion handler called when sending completes. Parameters:
///     - succeed: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendAIHealthAnalysisReport:(FitCloudAIHealthAnalysisReportModel *)report
                        completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

/// Sends AI-generated health advice recommendations to the watch
/// - Parameters:
///   - advices: The AI health advice model containing the recommendations
///   - completion: A completion handler called when sending completes. Parameters:
///     - succeed: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendAIHealthAdvices:(FitCloudAIHealthAdvicesModel *)advices
                 completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

#pragma mark - AI Diet

/// Sends AI-generated diet advice to the watch.
/// - Parameters:
///   - responseCode: The response code indicating the type of diet advice.
///   - advices: The diet advice text to be sent, or `nil` if not applicable.
///   - completion: A completion handler called when the operation finishes.
///     - succeed: `YES` if the advice was successfully sent, `NO` otherwise.
///     - error: An error object if the operation failed, or `nil` on success.
+ (void)sendAIDietAdvicesWithResponseCode:(FitCloudAIDietResponseCode)responseCode
                                  advices:(NSString *_Nullable)advices
                               completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

#pragma mark - AI fat loss diet plan

/// Sends AI-generated diet plan to the watch.
/// - Parameters:
///   - responseCode: The response code indicating the type of diet plan.
///   - planText: The diet plan text to be sent, or `nil` if not applicable.
///   - completion: A completion handler called when the operation finishes.
///     - succeed: `YES` if the advice was successfully sent, `NO` otherwise.
///     - error: An error object if the operation failed, or `nil` on success.
+ (void)sendAIDietPlanWithResponseCode:(FitCloudAIDietPlanResponseCode)responseCode
                              planText:(NSString *_Nullable)planText
                            completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

#pragma mark - Daily AI Health Recommendations

/// Generates daily AI health recommendations based on the provided health data for a specific date.
/// - Parameters:
///   - date: The date for which to generate health recommendations.
///   - sleepDataModel: The sleep data model containing sleep-related metrics.
///   - hrvDataModel: The heart rate variability data model containing HRV metrics.
///   - activityDataModel: The activity data model containing daily activity metrics.
///   - language: The language code for the returned recommendations, e.g. "en-US".
///     > Important: Language identifiers must follow the hyphenated format specification, e.g.: `en-US`
///     - Part1: Language code (ISO 639-1) - Two letters identifying the base language (e.g., "en" for English)
///     - Part2: Country/Region code (ISO 3166-1) - Optional two letters specifying the country or region (e.g., "US" for United States)
///   - completion: A completion handler called when the generation completes. Parameters:
///     - recommendations: The generated daily AI health recommendations, or `nil` if generation failed.
///     - error: Error information if generation fails, `nil` on success.
+ (void)generateDailyAIHealthRecommendationsForDate:(NSDate *)date
                                          sleepData:(FitCloudSleepDataModel *_Nullable)ssleepDataModel
                                            hrvData:(FitCloudHRVDataModel *_Nullable)hrvDataModel
                                       activityData:(FitCloudActivityDataModel *_Nullable)activityDataModel
                                           language:(NSString *_Nullable)language
                                         completion:
                                             (void (^_Nullable)(
                                                 FitCloudDailyAIHealthRecommendationsModel *_Nullable recommendations,
                                                 NSError *_Nullable error))completion;

#pragma mark - World clock

/// Sends world clock settings to the watch
/// - Parameters:
///   - worldClockArray: Array of world clock models to sync to the watch
///   - completion: The completion handler called when sending completes
///     - succeed: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendWorldClockArray:(NSArray<FitCloudWorldClockModel *> *)worldClockArray
                 completion:(void (^_Nullable)(BOOL succeed, NSError *_Nullable error))completion;

/// Queries world clock settings from the watch
/// - Parameters:
///   - completion: The completion handler called with the query results
///     - succeed: Whether the query was successful
///     - worldClockArray: Array of world clock models retrieved from the watch, nil if query fails
///     - error: Error information if query fails, nil on success
+ (void)queryWorldClockArrayWithCompletion:
    (void (^_Nullable)(BOOL succeed,
                       NSArray<FitCloudWorldClockModel *> *_Nullable worldClockArray,
                       NSError *_Nullable error))completion;

#pragma mark - Device Passcode

/// Queries the device passcode from the device
/// - Parameters:
///   - completion: The completion handler called with the query results
///     - succeed: Whether the query was successful
///     - enabled: Whether the device passcode is enabled
///     - passcode: The device passcode if query successful, nil otherwise
///     - error: Error information if query fails, nil on success
+ (void)queryDevicePasscodeWithCompletion:
    (void (^_Nullable)(BOOL succeed, BOOL enabled, NSString *_Nullable passcode, NSError *_Nullable error))completion;

#pragma mark - Device Storage

/// Returns whether the device supports external storage.
/// - Returns: `YES` if external storage is supported, `NO` otherwise.
+ (BOOL)isExternalStorageSupported;

/// Retrieves the device storage information, including storage type, total and remaining space, and counts of songs and audio recordings.
/// - Parameters:
///   - completion: The completion handler called with the storage information
///     - success: Whether the operation was successful
///     - storageInfo: The device storage information
///     - error: The error object if the operation fails
+ (void)fetchDeviceStorageInfoWithCompletion:(void (^_Nullable)(BOOL success,
                                                                FitCloudStorageInfoModel *_Nullable storageInfo,
                                                                NSError *_Nullable error))completion;

#pragma mark - Song File

/// Retrieves the list of song files stored on the device.
/// - Parameters:
///   - completion: The completion handler called with the song file list
///     - success: Whether the operation was successful
///     - songFileArray: The array of song file information
///     - error: The error object if the operation fails
+ (void)fetchSongFileListWithCompletion:(void (^_Nullable)(BOOL success,
                                                           NSArray<FitCloudFileInfoModel *> *_Nullable songFileArray,
                                                           NSError *_Nullable error))completion;

/// Deletes the song file with the specified file name.
/// - Parameters:
///   - fileName: The file name of the song file to delete
///   - completion: The completion handler called when the operation completes
+ (void)deleteSongFileWithName:(NSString *_Nonnull)fileName completion:(FitCloudCompletionHandler _Nullable)completion;

/// Deletes all song files stored on the device.
/// - Parameters:
///   - completion: The completion handler called when the operation completes
+ (void)deleteAllSongFilesWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Retrieves the detail of a song file with the specified file name.
/// - Parameters:
///   - fileName: The file name of the song file to query
///   - completion: The completion handler called with the song file detail
///     - success: Whether the operation was successful
///     - fileDetailsInfo: The song file details information. `nil` indicates the file does not exist or has been deleted.
///     - error: The error object if the operation fails
+ (void)fetchSongFileDetailWithName:(NSString *_Nonnull)fileName
                         completion:(void (^_Nullable)(BOOL success,
                                                       FitCloudFileDetailsInfoModel *_Nullable fileDetailsInfo,
                                                       NSError *_Nullable error))completion;

/// Send song file to the smart watch
/// This method should be called on a background thread if possible
/// - Parameters:
///   - filePath: Path to the song file (MP3 format)
///   - progressHandler: song upload progress callback
///     - progress: progress value, range 0.0–1.0
///   - completionHandler: The completion handler called when the transfer completes
///     - success: whether upload success
///     - avgSpeed: the avg transfer speed, kB/s
///     - error: error information if failed
+ (void)sendSongFile:(NSString *_Nonnull)filePath
            progress:(void (^_Nullable)(CGFloat progress))progressHandler
          completion:(void (^_Nullable)(BOOL success, CGFloat avgSpeed, NSError *_Nullable error))completionHandler;

/// Cancel the ongoing song file transfer if needed
/// - Parameters:
///   - completion: The completion handler called when the cancellation completes
///     - success: whether the cancellation succeeded
///     - error: error information if failed
+ (void)cancelSendSongFileIfNeededWithCompletion:(void (^_Nullable)(BOOL success, NSError *_Nullable error))completion;

#pragma mark - Audio Recording File

/// Retrieves the list of audio recording files stored on the device.
/// - Parameters:
///   - completion: The completion handler called with the audio recording file list
///     - success: Whether the operation was successful
///     - audioRecordingFileArray: The array of audio recording file information
///     - error: The error object if the operation fails
+ (void)fetchAudioRecordingFileListWithCompletion:
    (void (^_Nullable)(BOOL success,
                       NSArray<FitCloudFileInfoModel *> *_Nullable audioRecordingFileArray,
                       NSError *_Nullable error))completion;

/// Deletes the audio recording file with the specified file name.
/// - Parameters:
///   - fileName: The file name of the audio recording file to delete
///   - completion: The completion handler called when the operation completes
+ (void)deleteAudioRecordingFileWithName:(NSString *_Nonnull)fileName
                              completion:(FitCloudCompletionHandler _Nullable)completion;

/// Deletes all audio recording files stored on the device.
/// - Parameters:
///   - completion: The completion handler called when the operation completes
+ (void)deleteAllAudioRecordingFilesWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Retrieves the detail of an audio recording file with the specified file name.
/// - Parameters:
///   - fileName: The file name of the audio recording file to query
///   - completion: The completion handler called with the audio recording file detail
///     - success: Whether the operation was successful
///     - fileDetailsInfo: The audio recording file details information. `nil` indicates the file does not exist or has been deleted.
///     - error: The error object if the operation fails
+ (void)fetchAudioRecordingFileDetailWithName:(NSString *_Nonnull)fileName
                                   completion:
                                       (void (^_Nullable)(BOOL success,
                                                          FitCloudFileDetailsInfoModel *_Nullable fileDetailsInfo,
                                                          NSError *_Nullable error))completion;

/// Fetches an audio recording file from the device and saves it locally.
/// After the local file is saved successfully, the corresponding recording is deleted from the device.
/// A disconnect or receive timeout fails the download and removes the incomplete local file.
/// Downloads do not resume automatically. If device-side deletion fails after download,
/// completion returns NO with the completed local file path.
/// - Parameters:
///   - fileName: The file name of the audio recording file to fetch
///   - progress: The progress handler called with the download progress (0.0–1.0)
///   - completion: The completion handler called when the fetch completes
///     - success: Whether both the download and device-side deletion were successful
///     - filePath: The local path where the file was saved
///     - error: The error object if the operation fails
+ (void)fetchAudioRecordingFileWithName:(NSString *_Nonnull)fileName
                               progress:(void (^_Nullable)(CGFloat progress))progress
                             completion:(void (^_Nullable)(BOOL success,
                                                           NSString *_Nullable filePath,
                                                           NSError *_Nullable error))completion;

#pragma mark - Offline Maps File

/// Obtains watch authorization, downloads circular region maps and creates a local tar file.
/// Requires a connected, initialized watch and FitCloudOfflineMaps linked with -ObjC.
/// The networking plugin is discovered automatically when downloading.
/// Authorization, region and zoom levels are obtained from the watch automatically.
/// - longitude: Center longitude, -180...180 degrees. No coordinate conversion is performed.
/// - latitude: Center latitude, -90...90 degrees, using the same coordinate system as longitude.
/// - radius: Radius in kilometers, an integer from 2 to 25. Actual coverage may be larger.
/// - progress: Optional download/packaging progress, 0...1, on the main queue; not a byte percentage.
/// - completion: Called once on the main queue with a local tar URL, or an error. Remove the file after use.
/// - Returns: An optional-to-retain cancellation handle. Transfer to the watch is a separate operation.
+ (id<FitCloudCancellable>)downloadOfflineMapsWithLongitude:(double)longitude
    latitude:(double)latitude radius:(NSUInteger)radius
    progress:(void (^_Nullable)(double progress))progress
    completion:(void (^)(NSURL *_Nullable tarURL, NSError *_Nullable error))completion;

/// Pushes a prepared offline map tar archive using OTA file type 25.
/// Pass the tar file returned by downloadOfflineMapsWithLongitude:latitude:radius:progress:completion:.
/// Requires firmware.withOfflineMaps and the new OTA transfer service.
/// - Parameters:
///   - filePath: Local .tar file path. The filename must not exceed 64 UTF-8 bytes.
///   - progress: Transfer progress, from 0.0 to 1.0.
///   - completion: Called on preparation/start failure or transfer completion; avgSpeed is in kB/s.
+ (void)sendOfflineMapsFile:(NSString *)filePath
                  progress:(void (^_Nullable)(CGFloat progress))progress
                completion:(void (^_Nullable)(BOOL success, CGFloat avgSpeed, NSError *_Nullable error))completion;

/// Retrieves the list of offline map files stored on the device.
/// - Parameters:
///   - completion: The completion handler called with the offline map file list
///     - success: Whether the operation was successful
///     - offlineMapsFileArray: The array of offline map file information
///     - error: The error object if the operation fails
+ (void)fetchOfflineMapsFileListWithCompletion:
    (void (^_Nullable)(BOOL success,
                       NSArray<FitCloudFileInfoModel *> *_Nullable offlineMapsFileArray,
                       NSError *_Nullable error))completion;

/// Deletes the offline map file with the specified file name.
/// - Parameters:
///   - fileName: The file name of the offline map file to delete
///   - completion: The completion handler called when the operation completes
+ (void)deleteOfflineMapsFileWithName:(NSString *_Nonnull)fileName
                           completion:(FitCloudCompletionHandler _Nullable)completion;

/// Deletes all offline map files stored on the device.
/// - Parameters:
///   - completion: The completion handler called when the operation completes
+ (void)deleteAllOfflineMapsFilesWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Retrieves the detail of an offline map file with the specified file name.
/// - Parameters:
///   - fileName: The file name of the offline map file to query
///   - completion: The completion handler called with the offline map file detail
///     - success: Whether the operation was successful
///     - fileDetailsInfo: The offline map file details information. `nil` indicates the file does not exist or has been deleted.
///     - error: The error object if the operation fails
+ (void)fetchOfflineMapsFileDetailWithName:(NSString *_Nonnull)fileName
                                completion:
                                       (void (^_Nullable)(BOOL success,
                                                          FitCloudFileDetailsInfoModel *_Nullable fileDetailsInfo,
                                                          NSError *_Nullable error))completion;

/// Clears danmaku (barrage) on the device.
/// - Parameters:
///   - mode: The clear mode (all, mine, or friend)
///   - completion: The completion handler called when the operation completes
+ (void)clearDanmakuWithMode:(FitCloudDanmakuClearMode)mode
                  completion:(FitCloudCompletionHandler _Nullable)completion;

/// Sends danmaku (barrage) items to the device.
/// - Parameters:
///   - danmakuArray: An array of danmaku models to send
///   - completion: The completion handler called when the operation completes
+ (void)sendDanmakuArray:(NSArray<FitCloudDanmakuModel *> *_Nonnull)danmakuArray
              completion:(FitCloudCompletionHandler _Nullable)completion;

/// Deletes a single danmaku by its index in the full list returned by `queryDanmakuArrayWithCompletion:`.
/// - Parameters:
///   - index: The zero-based index of the danmaku to delete
///   - completion: The completion handler called when the operation completes
+ (void)deleteDanmakuAtIndex:(NSInteger)index
                  completion:(FitCloudCompletionHandler _Nullable)completion;

/// Queries the full danmaku list from the device.
/// - Parameters:
///   - completion: Called when the query completes. `danmakuArray` contains all danmaku when successful; `error` describes the failure when unsuccessful.
+ (void)queryDanmakuArrayWithCompletion:(void (^_Nullable)(BOOL success,
                                                           NSArray<FitCloudDanmakuModel *> *_Nullable danmakuArray,
                                                           NSError *_Nullable error))completion;

@end

/// FitCloudKit Bind Module
@interface FitCloudKit (Bind)

#pragma mark 是否已经绑定

/// 是否已经绑定
+ (BOOL)alreadyBound;

#pragma mark 检查用户是否已经绑定

/// 检查用户是否已经绑定
/// - Parameters:
///   - userId: 用户 Id
/// - Returns:
///  YES 已经绑定 NO 未绑定
+ (BOOL)isUserAlreadyBound:(NSString *)userId;

#pragma mark 绑定用户

/// 绑定用户
/// - Parameters:
///   - userId: 用户 Id
///   - randomCode: 随机码，如果没有，则填 nil，仅部分项目有该功能
///   - bAbort: 如果已经存在绑定用户是否终止，当为 FALSE 时，自动先解绑并绑定新的用户
///   - block: 结果回调
+ (void)bindUserObject:(NSString *)userId
            randomCode:(NSString *_Nullable)randomCode
          abortIfExist:(BOOL)bAbort
                 block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark 最后绑定时间

/// 最后绑定时间
+ (NSDate *_Nullable)lastBindDate;

#pragma mark 用户解绑

/// 用户解绑
/// - Parameters:
///   - shouldDisconnectWhenSuccess: 解绑成功后是否应该自动断开连接
///   - block: 结果回调
+ (void)unbindUserObject:(BOOL)shouldDisconnectWhenSuccess block:(FitCloudCompletionHandler _Nullable)block;

@end

/// FitCloudKit Sports Module
@interface FitCloudKit (Sports)

#pragma mark 请求最新的健康测量数据

/// 请求最新的健康测量数据
/// - Parameters:
///   - block: 结果回调
+ (void)requestLatestHealthMeasurementDataWithBlock:(FitCloudLatestHealthMeasurementDataResultBlock _Nullable)block;

#pragma mark 请求当天运动健康数据信息

/// 请求当天运动健康数据信息
/// - Parameters:
///   - block: 结果回调
+ (void)requestHealthAndSportsDataTodayWithBlock:(FitCloudHealthAndSportsDataTodayResultBlock _Nullable)block;

#pragma mark 启动/停止实时健康测量（心率、血氧、血压、呼吸频率等）

/// 启动/停止实时健康测量（心率、血氧、血压、呼吸频率等）
/// - Parameters:
///   - rtmParam: 实时测量参数
///   - block: 调用结果回调
+ (void)requestRealTimeHealthMeasuring:(FitCloudRealTimeHealthMeasuringParam *_Nonnull)rtmParam
                                 block:(FitCloudCompletionHandler _Nullable)block;

#pragma mark V2 ECG measurement

/// Starts V2 ECG measurement.
///
/// Measurement updates are delivered through ``FitCloudCallback/onECGMeasurementV2Event:``.
/// Errors are delivered through ``FitCloudCallback/onECGMeasurementV2Error:``.
/// Pass 0 for either requested value to let the device choose its default.
///
/// - Parameters:
///   - samplingRate: The requested sampling rate, in hertz.
///   - durationInSeconds: The requested measurement duration, in seconds.
///   - completion: Called with the result of starting the measurement.
+ (void)startECGMeasurementV2WithSamplingRate:(UInt16)samplingRate
                             durationInSeconds:(UInt16)durationInSeconds
                                    completion:(FitCloudCompletionHandler _Nullable)completion;

/// Stops V2 ECG measurement.
///
/// Stopping the measurement explicitly does not produce a completed event.
+ (void)stopECGMeasurementV2WithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark 手动同步历史运动健康数据

/// 手动同步历史运动健康数据
/// - Parameters:
///   - option: 选项，默认 `FITCLOUDDATASYNCOPTION_LEGACY`
///   - progress: 进度回调
///   - block: 结果回调
///   - finished: 结束回调，如果你希望在数据同步结束后执行一些其他指令，请在这里操作
+ (void)manualSyncDataWithOption:(FITCLOUDDATASYNCOPTION)option
                        progress:(FitCloudDataManualSyncProgress _Nullable)progress
                           block:(FitCloudDataManualSyncResultBlock _Nullable)block
                        finished:(FitCloudDataManualSyncFinishBlock _Nullable)finished;

#pragma mark 请求当天睡眠调试数据

/// 请求当天睡眠调试数据
/// - Parameters:
///   - block: 结果回调，代表请求是否成功，不代表数据返回成功
+ (void)requestSleepDebugDataWithBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark - Companion Workout

/// Is companion workout supported
/// - Returns: YES if supported, NO otherwise
+ (BOOL)isCompanionWorkoutSupported;

/// Send companion workout event
/// - Parameters:
///   - event: Companion workout event
///   - completion: The completion handler
///     - success: Indicator whether the operation is successful
///     - error: Error information if the operation failed
+ (void)sendCompanionWorkoutEvent:(FitCloudCompanionWorkoutEventModel *_Nonnull)event
                       completion:(FitCloudCompletionHandler _Nullable)completion;

/// Send companion workout periodic report data
/// - Parameters:
///   - data: Companion workout periodic report data
///   - completion: The completion handler
///     - success: Indicator whether the operation is successful
///     - error: Error information if the operation failed
+ (void)sendCompanionWorkoutPeriodicReportData:(FitCloudCompanionWorkoutApp2DevicePeriodicReportDataModel *_Nonnull)data
                                    completion:(FitCloudCompletionHandler _Nullable)completion;

/// Query companion workout info
/// - Parameters:
///   - completion: The completion handler
///     - success: Indicator whether the operation is successful
///     - error: Error information if the operation failed
///     - workoutInfo: Companion workout info
+ (void)queryCompanionWorkoutInfoWithCompletion:
    (void (^_Nullable)(BOOL success,
                       FitCloudCompanionWorkoutInfoModel *_Nullable workoutInfo,
                       NSError *_Nullable error))completion;

/// Query the display items for a companion workout
/// - Parameters:
///   - workoutType: The companion workout type to query
///   - completion: The completion handler
///     - success: Indicator whether the operation is successful
///     - displayItems: Display item values defined by `WORKOUTDATAITEMDISPLAY`, nil if the query failed
///     - error: Error information if the operation failed
+ (void)queryCompanionWorkoutDisplayConfigForWorkoutType:(FitCloudWorkoutType)workoutType
                                               completion:
    (void (^_Nullable)(BOOL success,
                       NSArray<NSNumber *> *_Nullable displayItems,
                       NSError *_Nullable error))completion;

#pragma mark 开启GSensor

/// 开启 GSensor
/// - Parameters:
///   - block: 结果回调
+ (void)openGSensorWithBlock:(FitCloudOpenGSensorResultBlock _Nullable)block;

#pragma mark 关闭GSensor

/// 关闭 GSensor
///  - Parameters:
///    - block: 结果回调
+ (void)closeGSensorWithBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark 开启体感游戏心率

/// 开启体感游戏心率
/// - Parameters:
///   - completion: 结果回调
+ (void)openGameHeartRateWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark 关闭体感游戏心率

/// 关闭体感游戏心率
/// - Parameters:
///   - completion: 结果回调
+ (void)closeGameHeartRateWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

@end

/// FitCloudKit RemoteCtrl Module
@interface FitCloudKit (RemoteCtrl)

#pragma mark APP通知手表当前APP的相机状态（前台/后台）

/// APP 通知手表当前 APP 的相机状态（前台/后台）
/// - Parameters:
///   - state: APP 相机状态（前台/后台）
///   - block: 结果回调
+ (void)notifyAppCameraState:(APPCAMERASTATE)state withBlock:(FitCloudCompletionHandler _Nullable)block;

#pragma mark APP通知手表切换前后摄像头是否成功

/// APP 通知手表切换前后摄像头是否成功
/// - Parameters:
///   - success: APP 切换前后摄像头是否成功
///   - completion: 结果回调
+ (void)notifyAppToggleCameraResult:(BOOL)success completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark 通知手表第三方外设启停操作结果

/// 通知手表第三方外设启停操作结果
/// - Parameters:
///   - result: 结果
///   - block: 结果回调
+ (void)notifyThirdPartyPeripheralStartStopResult:(THIRDPARTYPERIPHERALACTIONRESULT)result
                                        withBlock:(FitCloudCompletionHandler)block;

#pragma mark 通知手表第三方外设数据

/// 通知手表第三方外设数据
/// - Parameters:
///   - peripheral: 外设
///   - value: 数据
///   - block: 结果回调
+ (void)notifyThirdPartyPeripheral:(THIRDPARTYPERIPHERAL)peripheral
                             value:(CGFloat)value
                         withBlock:(FitCloudCompletionHandler)block;
@end

/// FitCloudKit Dump Module
@interface FitCloudKit (Dump)

#pragma mark 发送Alexa结果

/// 发送 Alexa 结果
/// - Parameters:
///   - text: 结果
///   - errorCode: 错误码
///   - block: 结果回调
+ (void)sendAlexaResult:(NSString *)text
                   with:(ALEXAINVOKEERROR)errorCode
              withBlock:(FitCloudCompletionHandler _Nullable)block;

@end

/// FitCloudKit DeviceLog Module
@interface FitCloudKit (DeviceLogs)

#pragma mark Request Device Debug Logs

/// Request Device Debug Logs
/// - Parameters:
///   - completion: the completion callback
+ (void)requestDeviceDebugLogsDataWithCompletion:
    (void (^_Nullable)(BOOL success, NSData *_Nullable logsData, NSError *_Nullable error))completion;

@end

/// FitCloudKit AIAsking Module.
///
/// These APIs coordinate one AIAsking turn between the app and device; they do not start or manage
/// the app's AI service. Start/cancel are app-initiated operations, while accept/reject answer a
/// matching device request. App-initiated SDK sessions always request device Opus. A device request
/// reports its audio source; accepted non-Opus requests complete without an SDK media session.
/// The app owns AI service, ASR, result generation, and UI lifecycles.
/// Scene enter/exit/confirmation callbacks remain separate from the coordination-session lifecycle.
@interface FitCloudKit (AIAsking)

/// Returns the AI agent selected by the device for subsequent single-turn AIAsking requests.
/// The selection is persistent device state and is not cleared when an individual voice session ends.
/// - Returns: The selected agent, or `FitCloudAIAskingAgentUnspecified` when no agent has been selected.
+ (FitCloudAIAskingAgent)selectedAIAskingAgent;

/// Establishes an AIAsking coordination session initiated by the app.
/// Start the app-owned AIAsking/ASR service before calling this method. This SDK-managed path always
/// requests device-captured Opus audio.
/// - Parameter completion: Called after the device responds. `success` is `YES` only when both sides enter the coordinated state;
///     otherwise `failureReason` describes a device-side start failure and `error` describes an SDK or communication failure.
/// - Important: Only one AI business session may be pending or active at a time.
+ (void)startAIAskingVoiceSessionWithCompletion:(FitCloudAIStartCompletion _Nullable)completion;

/// Cancels the active single-turn AIAsking voice session before voice transmission completes.
/// - Parameter completion: Called after the device confirms the cancellation. `error` is non-nil when the command fails
///   or no matching AIAsking session is active.
+ (void)cancelAIAskingVoiceSessionWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Accepts a pending AIAsking start request previously reported through `FitCloudCallback`.
/// Call this method only after the app has started its AIAsking service. This method coordinates
/// device state; it does not start the AI service or audio capture.
/// - Parameter completion: Called after the device responds.
///   - success: Whether the start handshake succeeded. Device Opus then enters an SDK media session;
///     SCO and phone microphone do not.
///   - deviceSideExceptionOccurred: Whether the device reported an exception after the app accepted the request.
///   - error: An SDK or communication error. If `deviceSideExceptionOccurred` is `YES`, stop the
///     app-owned service as appropriate.
+ (void)acceptDeviceAIAskingStartRequestWithCompletion:
    (void (^_Nullable)(BOOL success,
                       BOOL deviceSideExceptionOccurred,
                       NSError *_Nullable error))completion;

/// Rejects a pending AIAsking start request previously reported through `FitCloudCallback`.
/// - Parameters:
///   - reason: The app-side business reason for rejecting the request.
///   - completion: Called after the rejection is delivered, or with an error if there is no matching pending request.
+ (void)rejectDeviceAIAskingStartRequestWithReason:(FitCloudAIStartRejectionReason)reason
                                         completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Send AIAsking ASR result to the watch device

/// Send the AIAsking ASR (Automatic Speech Recognition) result to the watch.
/// - Parameters:
///   - text: The ASR result text to send
///   - errorCode: The ASR error code to send
///   - completion: A completion handler called when sending completes. Parameters:
///     - success: Whether sending was successful
///     - error: Error information if sending fails, nil on success
/// >Warning: This method is only supported on select watch models that implement AIAsking ASR-result confirmation.
///           Do **not** call it on unsupported devices.
///           Always verify device capability before use.
+ (void)sendAIAskingASRResult:(NSString *_Nullable)text
                     errorCode:(FitCloudASRErrorCode)errorCode
                    completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Send AIAsking response to the watch device

/// Send an AIAsking response or custom error text to the watch.
/// - Parameters:
///   - text: The AIAsking response text or a custom error text.
///   - isEnd: Indicates whether this is the final answer content (`true`) or an intermediate update (`false`).
///     This value does not control the AIAsking voice-session lifecycle; the SDK ends that session when voice transmission completes.
///   - resultType: The type of content represented by the text.
///   - completion: A closure called when the send operation completes.
///               The closure receives a Boolean indicating success and an optional error.
+ (void)sendAIAskingResult:(NSString *)text
                      isEnd:(BOOL)isEnd
                 resultType:(FitCloudAIAskingResultType)resultType
                 completion:(FitCloudCompletionHandler _Nullable)completion;

@end

/// PCM audio playback on the connected device.
@interface FitCloudKit (PCMAudioPlayback)

/// Start PCM audio playback using the default format (16 kHz, mono) and bitrate (32000 bps).
/// The completion handler is called when the device is ready for audio data.
+ (void)startPCMAudioPlaybackWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Start PCM audio playback with the specified format and bitrate.
/// - Parameters:
///   - sampleRate: PCM sample rate. Supported values are 8000, 12000, 16000, 24000 and 48000 Hz.
///   - channels: Number of interleaved PCM channels, either 1 or 2.
///   - bitrate: Target bitrate in bits per second, from 500 through 65535.
///   - completion: Called when the device is ready for PCM data.
///
/// PCM samples must be signed 16-bit little-endian integers. Only one playback session may be
/// active at a time.
+ (void)startPCMAudioPlaybackWithSampleRate:(NSUInteger)sampleRate
                                   channels:(NSUInteger)channels
                                    bitrate:(NSUInteger)bitrate
                                 completion:(FitCloudCompletionHandler _Nullable)completion;

/// Queue PCM samples for playback.
///
/// Data must contain complete interleaved PCM samples matching the format specified when the
/// playback was started. Completion indicates whether the data was accepted for playback.
+ (void)appendPCMAudioData:(NSData *)pcmData
                completion:(FitCloudCompletionHandler _Nullable)completion;

/// Finish the current playback session.
///
/// The completion handler is called after the device confirms that the playback session ended.
+ (void)finishPCMAudioPlaybackWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Cancel the current playback session.
///
/// Pending audio data is discarded. Start a new playback session only after the cancellation
/// completion handler is called.
+ (void)cancelPCMAudioPlaybackWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

@end

/// AI chat coordination-session lifecycle.
///
/// These APIs synchronize AI chat feature state with the device; they do not start or manage the
/// app's external AI service. Use `start...` only for a session initiated by the app. When the device
/// requests a start through `FitCloudCallback`, start the app-owned AI service and call exactly one matching `accept...` or
/// `reject...` method. Only an accept completion can report `deviceSideExceptionOccurred`; if it does,
/// the SDK has already ended the failed start: stop the app-owned service, release local resources, and do not send stop or
/// reject. Once active, either the app or the device may end the session, regardless of who initiated it.
/// App-initiated SDK sessions always request device Opus. Accepted device SCO or phone-microphone
/// requests complete without an SDK media session. SDK-managed AI sessions are exclusive.
@interface FitCloudKit (AIChat)

/// Sends AI chat text to the device for display.
/// Requires `firmware.shouldShowAIChatTextOnDevice`; unsupported devices return
/// `FITCLOUDKITERROR_DEVICENOTSUPPORT` without sending a command.
/// - Parameters:
///   - text: The complete text accumulated so far, encoded as UTF-8; do not send only the latest delta.
///   - isEnd: `YES` for the final text update, `NO` for an intermediate update.
///     This flag does not end the AI chat session.
///   - resultType: The AIChat text result type.
///   - completion: Called with the send result and an error on failure.
+ (void)sendAIChatText:(NSString *)text
                 isEnd:(BOOL)isEnd
            resultType:(FitCloudAIChatResultType)resultType
            completion:(FitCloudCompletionHandler _Nullable)completion;

/// Establishes an AI chat coordination session initiated by the app.
/// Start the app-owned AI chat service before calling this method. This SDK-managed path always
/// requests device-captured Opus audio.
/// - Parameter completion: Called after the device responds. `success` is `YES` only when both sides enter the coordinated state;
///     otherwise `failureReason` describes a device-side start failure and `error` describes an SDK or communication failure.
/// - Important: Only one AI business session may be pending or active at a time.
+ (void)startAIChatSessionWithCompletion:(FitCloudAIStartCompletion _Nullable)completion;

/// Stops the active AI chat session.
/// - Parameter completion: Called after the device confirms the stop operation. `error` is non-nil when the command fails
///   or no matching AI chat session is active.
+ (void)stopAIChatSessionWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Accepts a pending AI chat start request previously reported through `FitCloudCallback`.
/// Call this method only after the app has started its AI chat service. This method coordinates
/// device state; it does not start the AI service or audio capture.
/// - Parameter completion: Called after the device responds.
///   - success: Whether the start handshake succeeded. Device Opus then enters an SDK media session;
///     SCO and phone microphone do not.
///   - deviceSideExceptionOccurred: Whether the device reported an exception after the app accepted the request.
///   - error: An SDK or communication error. If `deviceSideExceptionOccurred` is `YES`, the SDK has already
///     ended the failed start; stop the app-owned service as appropriate without calling stop
///     or reject. When acceptance succeeds with Opus, the device may begin sending multi-turn incremental audio.
+ (void)acceptDeviceAIChatSessionStartRequestWithCompletion:
    (void (^_Nullable)(BOOL success,
                       BOOL deviceSideExceptionOccurred,
                       NSError *_Nullable error))completion;

/// Rejects a pending AI chat start request previously reported through `FitCloudCallback`.
/// - Parameters:
///   - reason: The app-side business reason for rejecting the request.
///   - completion: Called after the rejection is delivered, or with an error if there is no matching pending request.
+ (void)rejectDeviceAIChatSessionStartRequestWithReason:(FitCloudAIStartRejectionReason)reason
                                              completion:(FitCloudCompletionHandler _Nullable)completion;

/// Enable or disable on-device voice wake-up.
/// - Parameters:
///   - enabled: Pass `YES` to enable wake-up, `NO` to disable it.
///   - completion: The closure invoked when the operation finishes.
///     - success: `YES` if the command was accepted, `NO` otherwise.
///     - error: An error object on failure, `nil` on success.
+ (void)setOnDeviceVoiceWakeUpEnabled:(BOOL)enabled completion:(FitCloudCompletionHandler _Nullable)completion;

/// Query the current enable state of on-device voice wake-up.
/// - Parameters:
///   - completion: The closure invoked with the query result.
///     - success: `YES` if the query succeeded, `NO` otherwise.
///     - enableState: The current enable state.
///     - error: An error object on failure, `nil` on success.
+ (void)queryOnDeviceVoiceWakeUpEnableStateWithCompletion:
    (void (^_Nullable)(BOOL success, FitCloudEnableState enableState, NSError *_Nullable error))completion;

@end

/// AI audio-recording coordination-session lifecycle. These APIs do not create files, upload audio,
/// transcribe recordings, or manage an external service. Start/stop are app-initiated operations;
/// accept/reject answer a matching device request. On-site and call recording are distinct scenes.
/// App-initiated SDK sessions always use device Opus. A device request reports its audio source;
/// accepted SCO or phone-microphone requests complete the handshake without an SDK media session.
@interface FitCloudKit (AIAudioRecording)

/// Establishes an AI audio-recording coordination session initiated by the app.
/// Start the app-owned recording business before calling this method. This SDK-managed path always
/// requests device-captured Opus audio.
/// - Parameters:
///   - scene: The on-site or call-recording business scene.
///   - completion: Called after the device responds. `success` is `YES` only when both sides enter the coordinated state;
///     otherwise `failureReason` describes a device-side start failure and `error` describes an SDK or communication failure.
/// - Important: Only one AI business session may be pending or active at a time.
+ (void)startAIAudioRecordingWithScene:(FitCloudAIAudioRecordingScene)scene
                            completion:(FitCloudAIStartCompletion _Nullable)completion;

/// Stops the active AI audio-recording session.
/// - Parameter completion: Called after the device confirms the stop operation. The SDK uses the active session context
///   to identify the recording scene; an error is returned when no recording session is active.
+ (void)stopAIAudioRecordingWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Accepts a pending AI audio-recording start request previously reported through `FitCloudCallback`.
/// Call this method only after the app has started its recording business. This method coordinates
/// device state; it does not start a service or audio capture.
/// - Parameters:
///   - scene: The recording scene received in the device start-request callback.
///   - completion: Called after the device responds.
///     - success: Whether the start handshake succeeded. Device Opus then enters an SDK media session;
///       SCO and phone microphone do not.
///     - deviceSideExceptionOccurred: Whether the device reported an exception after the app accepted the request.
///     - error: An SDK or communication error. If `deviceSideExceptionOccurred` is `YES`, stop the
///       app-owned business as appropriate.
+ (void)acceptDeviceAIAudioRecordingStartRequestForScene:(FitCloudAIAudioRecordingScene)scene
                                                completion:(void (^_Nullable)(BOOL success,
                                                                              BOOL deviceSideExceptionOccurred,
                                                                              NSError *_Nullable error))completion;

/// Rejects a pending AI audio-recording start request previously reported through `FitCloudCallback`.
/// - Parameters:
///   - scene: The recording scene received in the device start-request callback.
///   - reason: The app-side business reason for rejecting the request.
///   - completion: Called after the rejection is delivered, or with an error if the scene does not match the pending request.
+ (void)rejectDeviceAIAudioRecordingStartRequestForScene:(FitCloudAIAudioRecordingScene)scene
                                                   reason:(FitCloudAIStartRejectionReason)reason
                                               completion:(FitCloudCompletionHandler _Nullable)completion;

@end

/// Voice ride-hailing coordination-session lifecycle. These APIs synchronize the voice-input phase
/// with the device; they do not start or manage the app's ride-hailing service, ASR, or order lifecycle.
/// Start/cancel are app-initiated operations; accept/reject answer a matching device request.
/// App-initiated SDK sessions always use device Opus. A device request reports its audio source;
/// accepted SCO or phone-microphone requests complete the handshake without an SDK media session.
@interface FitCloudKit (VoiceRideHailing)

/// Establishes a voice ride-hailing coordination session initiated by the app.
/// Start the app-owned ride-hailing/ASR service before calling this method. This SDK-managed path
/// always requests device-captured Opus audio.
/// - Parameter completion: Called after the device responds. `success` is `YES` only when both sides enter the coordinated state;
///     otherwise `failureReason` describes a device-side start failure and `error` describes an SDK or communication failure.
/// - Important: Only one AI business session may be pending or active at a time.
+ (void)startVoiceRideHailingVoiceSessionWithCompletion:(FitCloudAIStartCompletion _Nullable)completion;

/// Cancels the active single-turn voice ride-hailing session before voice transmission completes.
/// - Parameter completion: Called after the device confirms the cancellation, or with an error when no matching session is active.
+ (void)cancelVoiceRideHailingVoiceSessionWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Accepts a pending voice ride-hailing start request previously reported through `FitCloudCallback`.
/// Call this method only after the app has started its ride-hailing service. This method coordinates
/// device state; it does not start the service or audio capture.
/// - Parameter completion: Called after the device responds.
///   - success: Whether the start handshake succeeded. Device Opus then enters an SDK media session;
///     SCO and phone microphone do not.
///   - deviceSideExceptionOccurred: Whether the device reported an exception after the app accepted the request.
///   - error: An SDK or communication error. If `deviceSideExceptionOccurred` is `YES`, stop the
///     app-owned service as appropriate.
+ (void)acceptDeviceVoiceRideHailingStartRequestWithCompletion:
    (void (^_Nullable)(BOOL success,
                       BOOL deviceSideExceptionOccurred,
                       NSError *_Nullable error))completion;

/// Rejects a pending voice ride-hailing start request previously reported through `FitCloudCallback`.
/// - Parameters:
///   - reason: The app-side business reason for rejecting the request.
///   - completion: Called after the rejection is delivered, or with an error if there is no matching pending request.
+ (void)rejectDeviceVoiceRideHailingStartRequestWithReason:(FitCloudAIStartRejectionReason)reason
                                                 completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Confirm

/// Send voice ride hailing confirm info to device
/// - Parameters:
///   - confirmModel: The confirm model containing the pickup, destination, vehicle type, estimated price and wait time
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingConfirmInfo:(FitCloudVoiceRideHailingConfirmModel *)confirmModel
                             completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Ordering

/// Send voice ride hailing ordering status to device
/// - Parameters:
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingStatusOrderingWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark No Driver

/// Send voice ride hailing no driver status to device
/// - Parameters:
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingStatusNoDriverWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Accepted

/// Send voice ride hailing accepted info to device
/// - Parameters:
///   - acceptedModel: The accepted model containing vehicle model, plate number, driver info, etc.
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingAcceptedInfo:(FitCloudVoiceRideHailingAcceptedModel *)acceptedModel
                              completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Canceled

/// Send voice ride hailing canceled status to device
/// - Parameters:
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingStatusCanceledWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Vehicle Arrived at Pickup

/// Send voice ride hailing arrived at pickup info to device
/// - Parameters:
///   - arrivedModel: The arrived at pickup model containing vehicle model, plate number, driver info, free wait time, etc.
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingArrivedAtPickupInfo:(FitCloudVoiceRideHailingArrivedAtPickupModel *)arrivedModel
                                     completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark On Trip

/// Send voice ride hailing on trip info to device
/// - Parameters:
///   - onTripModel: The on trip model containing remaining distance, estimated time to destination, estimated total price
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingOnTripInfo:(FitCloudVoiceRideHailingOnTripModel *)onTripModel
                            completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Payment Failed

/// Send voice ride hailing payment failed status to device
/// - Parameters:
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingStatusPaymentFailedWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Finished

/// Send voice ride hailing finished info to device
/// - Parameters:
///   - finishedModel: The finished model containing the total price
///   - completion: The completion handler called when the operation completes
///     - success: Whether the operation was successful
///     - error: Error information if the operation fails, nil on success
+ (void)sendVoiceRideHailingFinishedInfo:(FitCloudVoiceRideHailingFinishedModel *)finishedModel
                              completion:(FitCloudCompletionHandler _Nullable)completion;

@end

/// Translation coordination-session lifecycle. These APIs synchronize a translation utterance with
/// the device; they do not start or manage the app's translation service or ASR. The mode supplied to
/// accept/reject must match the pending device request. Standard and both conversation-translation
/// speakers are supported as separate business modes. App-initiated SDK sessions always use device
/// Opus; accepted device SCO or phone-microphone requests do not enter an SDK media session.
@interface FitCloudKit (Translate)

/// Establishes a translation coordination session initiated by the app.
/// Start the app-owned translation/ASR service before calling this method. This SDK-managed path
/// always requests device-captured Opus audio.
/// - Parameters:
///   - mode: Standard translation or one side of conversation translation.
///   - completion: Called after the device responds. `success` is `YES` only when both sides enter the coordinated state;
///     otherwise `failureReason` describes a device-side start failure and `error` describes an SDK or communication failure.
/// - Important: Only one AI business session may be pending or active at a time.
+ (void)startTranslationVoiceSessionWithMode:(FitCloudAITranslationVoiceMode)mode
                                   completion:(FitCloudAIStartCompletion _Nullable)completion;

/// Cancels the active single-turn translation voice session before voice transmission completes.
/// - Parameter completion: Called after the device confirms the cancellation. The SDK uses the active session context
///   to identify the translation mode; an error is returned when no translation session is active.
+ (void)cancelTranslationVoiceSessionWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Accepts a pending translation start request previously reported through `FitCloudCallback`.
/// Call this method only after the app has started its translation service. This method coordinates
/// device state; it does not start the service or audio capture.
/// - Parameters:
///   - mode: The translation mode received in the device start-request callback.
///   - completion: Called after the device responds.
///     - success: Whether the start handshake succeeded. Device Opus then enters an SDK media session;
///       SCO and phone microphone do not.
///     - deviceSideExceptionOccurred: Whether the device reported an exception after the app accepted the request.
///     - error: An SDK or communication error. If `deviceSideExceptionOccurred` is `YES`, stop the
///       app-owned service as appropriate.
+ (void)acceptDeviceTranslationVoiceSessionStartRequestForMode:(FitCloudAITranslationVoiceMode)mode
                                                    completion:(void (^_Nullable)(BOOL success,
                                                                                  BOOL deviceSideExceptionOccurred,
                                                                                  NSError *_Nullable error))completion;

/// Rejects a pending translation start request previously reported through `FitCloudCallback`.
/// - Parameters:
///   - mode: The translation mode received in the device start-request callback.
///   - reason: The app-side business reason for rejecting the request.
///   - completion: Called after the rejection is delivered, or with an error if the mode does not match the pending request.
+ (void)rejectDeviceTranslationVoiceSessionStartRequestForMode:(FitCloudAITranslationVoiceMode)mode
                                                         reason:(FitCloudAIStartRejectionReason)reason
                                                     completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Send Translation Result

/// Send translation result
/// - Parameters:
///   - text: The translation result text
///   - isEnd: Whether this is the final result
///   - textType: The type of text content
///             - TRANSLATETEXTTYPE_ORIGINAL: Original text content
///             - TRANSLATETEXTTYPE_TRANSLATION: Translated text content
///   - completion: The completion handler called when sending completes
+ (void)sendTranslationText:(NSString *)text
                      isEnd:(BOOL)isEnd
                 resultType:(TRANSLATETEXTTYPE)textType
                 completion:(FitCloudCompletionHandler _Nullable)completion;

#pragma mark Report Device AI Authentication Failed

/// Report to the watch that AI authentication failed for the current device.
/// This may indicate that the device has not been registered with the AI service provider.
/// - Parameters:
///   - completion: The completion handler
+ (void)reportDeviceAIAuthenticationFailed:(FitCloudCompletionHandler _Nullable)completion;

@end

@interface FitCloudKit (ASR)

/// Send ASR (Automatic Speech Recognition) result to watch
/// - Parameters:
///   - text: The ASR result text to send
///   - errorCode: The ASR error code to send
///   - completion: A completion handler called when sending completes. Parameters:
///     - success: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendASRResult:(NSString *_Nullable)text
            errorCode:(FitCloudASRErrorCode)errorCode
           completion:(FitCloudCompletionHandler _Nullable)completion;

@end

/// AI watch-face coordination-session lifecycle. These APIs synchronize the voice-input phase with
/// the device; they do not start or manage the app's AI/image-generation service or image lifecycle.
/// Start/cancel are app-initiated operations; accept/reject answer a matching device request.
/// App-initiated SDK sessions always use device Opus. A device request reports its audio source;
/// accepted SCO or phone-microphone requests complete the handshake without an SDK media session.
@interface FitCloudKit (AIWatchFace)

/// Establishes an AI watch-face coordination session initiated by the app.
/// Start the app-owned AI watch-face/ASR service before calling this method. This SDK-managed path
/// always requests device-captured Opus audio.
/// - Parameter completion: Called after the device responds. `success` is `YES` only when both sides enter the coordinated state;
///     otherwise `failureReason` describes a device-side start failure and `error` describes an SDK or communication failure.
/// - Important: Only one AI business session may be pending or active at a time.
+ (void)startAIWatchFaceVoiceSessionWithCompletion:(FitCloudAIStartCompletion _Nullable)completion;

/// Cancels the active single-turn AI watch-face voice session before voice transmission completes.
/// - Parameter completion: Called after the device confirms the cancellation, or with an error when no matching session is active.
+ (void)cancelAIWatchFaceVoiceSessionWithCompletion:(FitCloudCompletionHandler _Nullable)completion;

/// Accepts a pending AI watch-face start request previously reported through `FitCloudCallback`.
/// Call this method only after the app has started its AI watch-face service. This method coordinates
/// device state; it does not start the service or audio capture.
/// - Parameter completion: Called after the device responds.
///   - success: Whether the start handshake succeeded. Device Opus then enters an SDK media session;
///     SCO and phone microphone do not.
///   - deviceSideExceptionOccurred: Whether the device reported an exception after the app accepted the request.
///   - error: An SDK or communication error. If `deviceSideExceptionOccurred` is `YES`, stop the
///     app-owned service as appropriate.
+ (void)acceptDeviceAIWatchFaceStartRequestWithCompletion:
    (void (^_Nullable)(BOOL success,
                       BOOL deviceSideExceptionOccurred,
                       NSError *_Nullable error))completion;

/// Rejects a pending AI watch-face start request previously reported through `FitCloudCallback`.
/// - Parameters:
///   - reason: The app-side business reason for rejecting the request.
///   - completion: Called after the rejection is delivered, or with an error if there is no matching pending request.
+ (void)rejectDeviceAIWatchFaceStartRequestWithReason:(FitCloudAIStartRejectionReason)reason
                                            completion:(FitCloudCompletionHandler _Nullable)completion;

/// Sends an AI-generated photo to the connected watch device.
///
/// Use this method to transfer an AI-generated image to the watch for display. The transfer
/// progress is reported through the progress handler, and completion status through the completion handler.
///
/// - Parameters:
///   - image: The AI-generated UIImage to send to the watch
///   - progressHandler: A closure called periodically with transfer progress updates
///     - progress: The current transfer progress from 0.0 to 1.0
///   - completion: A closure called when the transfer completes
///     - succeed: Whether the transfer completed successfully
///     - avgSpeed: The average transfer speed in bytes per second
///     - error: An error object if the transfer failed, or nil on success
+ (void)sendAIGeneratedPhoto:(UIImage *)image
                    progress:(void (^_Nullable)(CGFloat progress))progressHandler
                  completion:(void (^_Nullable)(BOOL succeed, CGFloat avgSpeed, NSError *_Nullable error))completion;

/// Send AI photo generation result to watch
/// - Parameters:
///   - resultCode: The result code indicating generation status
///   - completion: A completion handler called when sending completes. Parameters:
///     - success: Whether sending was successful
///     - error: Error information if sending fails, nil on success
+ (void)sendAIPhotoGenerationResult:(FITCLOUDAIPHOTOGENRESULT)resultCode
                         completion:(FitCloudCompletionHandler _Nullable)completion;

@end

@interface FitCloudKit (IncomingCallPhoto)

/// Queries the suggested size for incoming call contact photos
/// - Parameters:
///   - completion: The completion handler called with the query result
///     - succeed: Whether the query was successful
///     - photoSize: An NSValue containing the suggested CGSize for photos, or nil if query failed
///     - error: An error object if the query failed, or nil on success
///
/// Use this method to get the recommended dimensions for contact photos that will be displayed for incoming calls on the watch.
/// The watch may have specific size requirements to optimize display and storage of these photos.
+ (void)queryIncomingCallPhotoSuggestedSizeWithCompletion:
    (void (^_Nullable)(BOOL succeed, NSValue *_Nullable photoSize, NSError *_Nullable error))completion;

/// Queries the available photo slots for incoming call display on the watch
/// - Parameters:
///   - completion: A block called when the query completes
///     - succeed: Whether the query was successful
///     - slots: An array of photo slot models containing information about each available slot, or nil if query failed
///     - error: Any error that occurred during the query, or nil if successful
+ (void)queryIncomingCallPhotoSlotsWithCompletion:
    (void (^_Nullable)(BOOL succeed,
                       NSArray<FitCloudIncomingCallPhotoSlotModel *> *_Nullable slots,
                       NSError *_Nullable error))completion;

/// Updates a photo slot for incoming call display on the watch
/// - Parameters:
///   - slotIndex: The index of the photo slot to update (0-based)
///   - phoneNumber: The phone number associated with this photo
///   - image: The contact photo to display for incoming calls
///   - progressHandler: A block called with progress updates during the transfer (0.0 to 1.0)
///   - completion: A block called when the update completes
///     - succeed: Whether the update was successful
///     - avgSpeed: The average transfer speed in bytes per second
///     - error: Any error that occurred during the update, or nil if successful
+ (void)updateIncomingCallPhotoSlot:(NSUInteger)slotIndex
                    withPhoneNumber:(NSString *)phoneNumber
                              photo:(UIImage *)image
                           progress:(void (^_Nullable)(CGFloat progress))progressHandler
                         completion:
                             (void (^_Nullable)(BOOL succeed, CGFloat avgSpeed, NSError *_Nullable error))completion;

/// Clears a photo slot used for incoming call display
/// - Parameters:
///   - slotIndex: The index of the photo slot to clear (0-based)
///   - completion: A block called when the clear operation completes
+ (void)clearIncomingCallPhotoSlot:(NSUInteger)slotIndex completion:(FitCloudCompletionHandler _Nullable)completion;

@end

@interface FitCloudKit (FestivalWish)

/// Sends festival wishes to the watch
/// - Parameters:
///   - wishArray: An array of festival wish time models containing the festival wishes to be sent
///   - completion: the completion callback
///
/// This method allows sending festival wishes and greetings to be displayed on the watch at specified times.
/// The wishes are defined using FitCloudFestivalWishTimeModel objects that specify the content and timing.
+ (void)sendFestivalWishArray:(NSArray<FitCloudFestivalWishTimeModel *> *)wishArray
                   completion:(FitCloudCompletionHandler _Nullable)completion;

@end

/// 拍照实时预览
@interface FitCloudKit (CameraLivePreview)

#pragma mark 发送相机实时预览图JPG图片数据

/// 发送拍照实时预览图 JPG 图片数据
/// - Parameters:
///   - imageDataArray: 相机实时预览图 JPG 图片数据数组，一张完整的图片需要从上到下按 n 等份切割后传输给手表
///   - userInfo: 用户附加信息
+ (void)sendCameraLivePreviewData:(NSArray<NSData *> *)imageDataArray userInfo:(NSDictionary *_Nullable)userInfo;

@end

/// 地图导航快照
@interface FitCloudKit (MapNavigationSnapshot)

#pragma mark 发送相机实时预览图JPG图片数据

/// 发送地图导航快照 JPG 图片数据
/// - Parameters:
///   - imageDataArray: 地图导航快照 JPG 图片数据数组，一张完整的图片需要从上到下按 n 等份切割后传输给手表
///   - userInfo: 用户附加信息
+ (void)sendMapNavigationSnapshotData:(NSArray<NSData *> *)imageDataArray userInfo:(NSDictionary *_Nullable)userInfo;

@end

/// FitCloudKit Mockup
@interface FitCloudKit (Mockup)

#pragma mark 模拟接收到远程手表发来的指令

/// mockup remote command
/// - Parameters:
///   - hexData: 十六进制字符串，0x 开头
+ (void)mockupRemoteCommandWithData:(NSString *)hexData;

@end

/// New OTA Module
@interface FitCloudKit (NewOTA)

/// Enables or disables factory test OTA mode (protocol 3.9.170).
/// Requires firmware.supportsFactoryTestOTAMode. Call before starting a firmware upgrade
/// and wait for successful completion. When enabled, the device vibrates throughout the upgrade.
/// - Parameters:
///   - enabled: YES to use factory test OTA mode; NO to use normal OTA mode.
///   - completion: Called when the device acknowledges the command or sending fails.
///     Success confirms command delivery, not completion of a firmware upgrade.
+ (void)setFactoryTestOTAModeEnabled:(BOOL)enabled
                        completion:(FitCloudCompletionHandler _Nullable)completion;


#pragma mark Check the New OTA Environment

/// Check whether the watch device currently meets the conditions for a new OTA upgrade, such as sufficient battery level, etc.
/// - Parameters:
///   - completion: The completion handler
///     - success: whether the watch device currently meets the conditions for a new OTA upgrade
///     - error: error information if check failed, or nil if successful
+ (void)checkNewOTAEnvironmentWithCompletion:(FitCloudNewOTAEnvironmentCheckCompletion)completion;

#pragma mark Send New OTA File

/// Send new OTA upgrade file
/// This method should be called on a background thread if possible
/// - Parameters:
///   - newOTAFilePath: The path to the new OTA upgrade file
///   - startResultHandler: Callback block for OTA upgrade start result, indicating whether the OTA start succeeded
///     - success: whether the OTA start succeeded
///     - error: error information if failed
///   - progressHandler: OTA upgrade progress callback
///     - progress: progress value, range 0.0–1.0
///   - completionHandler: The completion handler called when the transfer completes
///     - success: whether upgrade success
///     - avgSpeed: the avg transfer speed, kB/s
///     - error: error information if failed
+ (void)sendNewOTA:(NSString *_Nonnull)newOTAFilePath
       startResult:(FitCloudOTAStartResultHandler _Nullable)startResultHandler
          progress:(FitCloudOTAProgressHandler _Nullable)progressHandler
        completion:(FitCloudOTACompletionHandler _Nullable)completionHandler;

#pragma mark Cancel New OTA File Transfer

/// Cancel the ongoing new OTA file transfer if needed
/// - Parameters:
///   - completion: The completion handler called when the cancellation completes
///     - success: whether the cancellation succeeded
///     - error: error information if failed
+ (void)cancelSendTheNewOTAIfNeededWithCompletion:(FitCloudOTACancelCompletionHandler _Nullable)completion;

@end

NS_ASSUME_NONNULL_END

// Haylou
#import "FitCloudKit+Haylou.h"

// Huashengda
#import "FitCloudKit+Huashengda.h"

// transsion infinix
#import "FitCloudKit+TranssionInfinix.h"

// Transsion oraimo
#import "FitCloudKit+TranssionOraimo.h"

// Titan
#import "FitCloudKit+Titan.h"

// UGREEN
#import "FitCloudKit+UGreen.h"
