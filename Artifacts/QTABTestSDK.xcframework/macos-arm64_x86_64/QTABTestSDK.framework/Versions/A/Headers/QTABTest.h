//
//  QTABTest.h
//  QuickTrackingABTestSDK
//
//  Created by 付明玉 on 2024/8/19.
//

#import <Foundation/Foundation.h>
#import <QTABTestSDK/QTABTestConfigOptions.h>

NS_ASSUME_NONNULL_BEGIN

@interface QTABTest : NSObject

@property (class, nonatomic, readonly) QTABTest *sharedInstance;
@property (nonatomic, copy) OnABTestPropertyChangedBlock abPropertyChangedBlock;

/// 初始化QuickTracking ABTest iOS SDK
/// @param configOptions 初始化配置
+ (void)startWithConfigOptions:(QTABTestConfigOptions *)configOptions;

//读取本地缓存获取实验，缓存不存在时使用默认值
/// @param paramName 实验参数名
/// @param defaultValue 默认结果
/// @return 实验值
- (nullable id)fetchABTestFromCacheWithParamName:(NSString*)paramName
                                   defaultValue:(id)defaultValue;

//忽略本地缓存，从服务端获取数据，异步从服务端获取最新实验结果
/// @param paramName 实验参数名
/// @param defaultValue 默认结果
/// @param timeoutInterval 超时时间，单位为秒
/// @param completionHandler 主线程回调，返回实验结果
- (void)fetchABTestFromServerWithParamName:(NSString*)paramName
                             defaultValue:(id)defaultValue
                          timeoutInterval:(NSTimeInterval)timeoutInterval
                        completionHandler:(void (^)(id _Nullable result))completionHandler;

//优先读取本地缓存，缓存不存在时从服务端获取数据
/// @param paramName 实验参数名
/// @param defaultValue 默认值
/// @param timeoutInterval 超时时间，单位为秒
/// @param completionHandler 主线程回调，返回实验结果
- (void)fetchABTestFromCacheThenServerWithParamName:(NSString*)paramName
                                      defaultValue:(id)defaultValue
                                   timeoutInterval:(NSTimeInterval)timeoutInterval
                                 completionHandler:(void (^)(id _Nullable result))completionHandler;

/// 设置是否在console输出SDK的日志信息
/// @param enable 开启/关闭 调试日志输出； YES：开启， NO：关闭，默认为 NO
+ (void)setLogEnabled:(BOOL)enable;

@end

NS_ASSUME_NONNULL_END


