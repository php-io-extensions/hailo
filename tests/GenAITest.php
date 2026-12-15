<?php

declare(strict_types=1);

use hailort\genai\{LLM, LLMParams};
use hailort\genai\LLMGeneratorCompletion\Status;
use hailort\VDevice;

/* HailoRT's chat_example. */
it('answers a chat message, a token at a time', function (): void {
    $hef = requireModel('HAILO_TEST_LLM_HEF');
    $llm = LLM::create(VDevice::create(), new LLMParams($hef));
    $params = $llm->create_generator_params();
    expect($params->set_max_generated_tokens(16))->toBe(HAILO_SUCCESS)
        ->and($params->set_do_sample(false))->toBe(HAILO_SUCCESS)
        ->and($llm->tokenize('Hello'))->not->toBe([]);

    $completion = $llm->generate([json_encode(['role' => 'user', 'content' => 'Say hello.'])], [], $params);
    $text = '';
    while ($completion->generation_status() === Status\GENERATING) {
        $text .= $completion->read();
    }

    expect($text)->not->toBe('')
        ->and($completion->generation_status())->toBeIn([Status\MAX_TOKENS_REACHED, Status\LOGICAL_END_OF_GENERATION])
        ->and($llm->get_context_usage_size())->toBeGreaterThan(0)
        ->and($llm->clear_context())->toBe(HAILO_SUCCESS);
});
