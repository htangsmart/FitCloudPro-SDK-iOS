#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// 可组合多个平台。传入 0 表示全部关闭。
typedef NS_OPTIONS(NSUInteger, FCSMPlatforms) {
    FCSMPlatformsNone = 0,
    FCSMPlatformsWhatsApp = 1 << 0,
    FCSMPlatformsTelegram = 1 << 1,
    FCSMPlatformsMAX = 1 << 2,
    FCSMPlatformsAll = FCSMPlatformsWhatsApp | FCSMPlatformsTelegram | FCSMPlatformsMAX,
};

NS_ASSUME_NONNULL_END
