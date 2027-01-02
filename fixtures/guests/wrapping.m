// A label can wait for Auto Layout to tell it the width before it has a height.
#import <UIKit/UIKit.h>

@interface WrappingLabel : UILabel
@end

@implementation WrappingLabel
- (CGSize)intrinsicContentSize {
    CGFloat w = self.preferredMaxLayoutWidth;
    return (CGSize){-1, w > 0 ? (w < 200 ? 74 : 48) : -1};
}
@end

static void report(UIView *board, UILabel *label) {
    [board setNeedsLayout];
    [board layoutIfNeeded];
    printf("%.0f %.0f %.0f\n", label.frame.size.width, label.frame.size.height, label.preferredMaxLayoutWidth);
}

int main(void) {
    @autoreleasepool {
        UIView *board = [[UIView alloc] initWithFrame:(CGRect){{0, 0}, {360, 500}}];
        UILabel *label = [WrappingLabel new];
        label.numberOfLines = 0;
        label.text = @"A walk in the woods";
        label.translatesAutoresizingMaskIntoConstraints = NO;
        [board addSubview:label];
        NSLayoutConstraint *width = [label.widthAnchor constraintEqualToConstant:300];
        width.active = YES;
        report(board, label);
        width.constant = 170;
        report(board, label);
        label.preferredMaxLayoutWidth = 220;
        report(board, label);
        label.preferredMaxLayoutWidth = 0;
        report(board, label);
        label.numberOfLines = 2;
        width.constant = 240;
        report(board, label);
        label.numberOfLines = 1;
        report(board, label);
        width.constant = 174;
        report(board, label);
        label.text = @"Main";
        report(board, label);
        label.preferredMaxLayoutWidth = 0;
        report(board, label);
        label.numberOfLines = 0;
        report(board, label);
    }
    return 0;
}
