// flags: -fobjc-arc -fno-objc-exceptions
// The four glass styles of a configured button, and a filled button for comparison.
#import <UIKit/UIKit.h>

@interface UIButtonConfiguration (Glass)
+ (instancetype)glassButtonConfiguration;
+ (instancetype)clearGlassButtonConfiguration;
+ (instancetype)prominentGlassButtonConfiguration;
+ (instancetype)prominentClearGlassButtonConfiguration;
@property (nonatomic) BOOL automaticallyUpdateForSelection;
@end

static void check(UIButtonConfiguration *style, NSString *name) {
    NSDirectionalEdgeInsets room = style.contentInsets;
    printf("%s size %ld corners %ld insets %.0f %.0f %.0f %.0f follows %d\n",
        name.UTF8String, (long)style.buttonSize, (long)style.cornerStyle,
        room.top, room.leading, room.bottom, room.trailing, style.automaticallyUpdateForSelection);
    style.title = name;
    UIButton *button = [UIButton buttonWithConfiguration:style primaryAction:nil];
    style.title = @"Changed";
    style.cornerStyle = 1;
    printf("button %s corners %ld\n", button.configuration.title.UTF8String, (long)button.configuration.cornerStyle);
}

int main(void) {
    @autoreleasepool {
        check([UIButtonConfiguration glassButtonConfiguration], @"Regular");
        check([UIButtonConfiguration clearGlassButtonConfiguration], @"Clear");
        check([UIButtonConfiguration prominentGlassButtonConfiguration], @"Prominent");
        check([UIButtonConfiguration prominentClearGlassButtonConfiguration], @"Prominent clear");
        check([UIButtonConfiguration filledButtonConfiguration], @"Filled");
    }
    return 0;
}
